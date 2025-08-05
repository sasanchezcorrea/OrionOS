//! Orion Language Code Generator
//! 
//! Generates machine code from the analyzed AST.

use crate::parser::{AstNode, Parameter};
use std::collections::HashMap;

use cranelift::prelude::*;
use cranelift_module::{Linkage, Module};
use cranelift_object::{ObjectBuilder, ObjectModule};
use cranelift_codegen::Context;
use cranelift_native;

pub struct CodeGenerator {
    backend: String,
}

impl CodeGenerator {
    pub fn new(backend: String) -> Self {
        Self { backend }
    }
    
    pub fn generate(&self, ast: &AstNode, output_path: &str) -> Result<(), String> {
        // Basic code generation stub
        match self.backend.as_str() {
            "llvm" => {
                #[cfg(feature = "llvm-backend")]
                {
                    self.generate_llvm(ast, output_path)
                }
                #[cfg(not(feature = "llvm-backend"))]
                {
                    Err("LLVM backend not enabled".to_string())
                }
            },
            "cranelift" => {
                self.generate_cranelift(ast, output_path)
            },
            _ => Err(format!("Unknown backend: {}", self.backend))
        }
    }
    
    #[cfg(feature = "llvm-backend")]
    fn generate_llvm(&self, _ast: &AstNode, _output_path: &str) -> Result<(), String> {
        // LLVM code generation stub
        Ok(())
    }
    
    fn generate_cranelift(&self, ast: &AstNode, output_path: &str) -> Result<(), String> {
        // Create the Cranelift context
        let mut flag_builder = settings::builder();
        flag_builder.set("use_colocated_libcalls", "false").unwrap();
        flag_builder.set("is_pic", "false").unwrap();
        let isa_builder = cranelift_native::builder().unwrap_or_else(|msg| {
            panic!("host machine is not supported: {}", msg);
        });
        let isa = isa_builder.finish(settings::Flags::new(flag_builder)).unwrap();

        // Create the object module
        let object_builder = ObjectBuilder::new(
            isa,
            "orion_module", 
            cranelift_module::default_libcall_names(),
        ).unwrap();
        let mut module = ObjectModule::new(object_builder);

        // Create a Cranelift context for function compilation
        let mut ctx = module.make_context();
        let mut func_ctx = FunctionBuilderContext::new();

        let mut codegen_ctx = CraneliftCodegenContext {
            module: &mut module,
            ctx: &mut ctx,
            func_ctx: &mut func_ctx,
            variables: HashMap::new(),
            variable_counter: 0,
        };

        // Generate code for the AST
        self.generate_ast_node(ast, &mut codegen_ctx)?;

        // Finalize the module and write to file
        let object_product = module.finish();
        let bytes = object_product.emit().unwrap();
        
        std::fs::write(output_path, bytes)
            .map_err(|e| format!("Failed to write object file: {}", e))?;

        Ok(())
    }

    fn generate_ast_node(&self, node: &AstNode, ctx: &mut CraneliftCodegenContext) -> Result<Option<Value>, String> {
        match node {
            AstNode::Program(statements) => {
                for stmt in statements {
                    self.generate_ast_node(stmt, ctx)?;
                }
                Ok(None)
            },
            AstNode::Function { name, parameters, body, return_type } => {
                self.generate_function(name, parameters, body, return_type.as_deref(), ctx)
            },
            AstNode::VariableDeclaration { name, var_type, initializer, is_const: _ } => {
                self.generate_variable(name, var_type.as_deref(), initializer.as_deref(), ctx)
            },
            AstNode::Binary { left, operator, right } => {
                self.generate_binary_op(operator, left, right, ctx)
            },
            AstNode::Number(_value) => {
                // Numbers are handled in local function context
                Ok(None)
            },
            AstNode::Identifier(name) => {
                self.generate_identifier(name, ctx)
            },
            AstNode::If { condition, then_branch, else_branch } => {
                self.generate_if(condition, then_branch, else_branch.as_deref(), ctx)
            },
            AstNode::Return(value) => {
                self.generate_return(value.as_deref(), ctx)
            },
            AstNode::Block(statements) => {
                self.generate_block(statements, ctx)
            },
            _ => Ok(None), // Handle other node types as needed
        }
    }

    fn generate_function(&self, name: &str, params: &[Parameter], body: &AstNode, return_type: Option<&str>, ctx: &mut CraneliftCodegenContext) -> Result<Option<Value>, String> {
        // Create function signature
        let mut sig = ctx.module.make_signature();
        
        // Add parameters to signature
        for param in params {
            let cranelift_type = match param.param_type.as_str() {
                "i32" => types::I32,
                "i64" => types::I64,
                "f64" => types::F64,
                _ => types::I64, // Default to i64
            };
            sig.params.push(AbiParam::new(cranelift_type));
        }

        // Add return type to signature
        let ret_type = match return_type {
            Some("i32") => types::I32,
            Some("i64") => types::I64,
            Some("f64") => types::F64,
            Some("void") | None => types::INVALID,
            _ => types::I64, // Default to i64
        };
        
        if ret_type != types::INVALID {
            sig.returns.push(AbiParam::new(ret_type));
        }

        // Declare the function
        let func_id = ctx.module
            .declare_function(name, Linkage::Export, &sig)
            .map_err(|e| format!("Failed to declare function: {}", e))?;

        // Define the function
        ctx.ctx.func.signature = sig;

        {
            let mut builder = FunctionBuilder::new(&mut ctx.ctx.func, ctx.func_ctx);
            let entry_block = builder.create_block();
            builder.append_block_params_for_function_params(entry_block);
            builder.switch_to_block(entry_block);
            builder.seal_block(entry_block);

            // Save the current builder in context
            let mut local_ctx = LocalFunctionContext {
                builder,
                variables: &mut ctx.variables,
                variable_counter: &mut ctx.variable_counter,
            };

            // Add parameters as variables
            for (i, param) in params.iter().enumerate() {
                let param_val = local_ctx.builder.block_params(entry_block)[i];
                let var = Variable::new(*local_ctx.variable_counter);
                *local_ctx.variable_counter += 1;
                let param_type = match param.param_type.as_str() {
                    "i32" => types::I32,
                    "i64" => types::I64,
                    "f64" => types::F64,
                    _ => types::I64,
                };
                local_ctx.builder.declare_var(var, param_type);
                local_ctx.builder.def_var(var, param_val);
                local_ctx.variables.insert(param.name.clone(), var);
            }

            // Generate function body
            let result = self.generate_ast_node_local(body, &mut local_ctx)?;

            // Handle return
            if let Some(ret_val) = result {
                local_ctx.builder.ins().return_(&[ret_val]);
            } else if ret_type == types::INVALID {
                local_ctx.builder.ins().return_(&[]);
            } else {
                // Return default value if no explicit return
                let default_val = match ret_type {
                    types::I32 | types::I64 => local_ctx.builder.ins().iconst(ret_type, 0),
                    types::F64 => local_ctx.builder.ins().f64const(0.0),
                    _ => return Err("Cannot generate default return value".to_string()),
                };
                local_ctx.builder.ins().return_(&[default_val]);
            }

            local_ctx.builder.finalize();
        }

        // Define the function in the module
        ctx.module
            .define_function(func_id, ctx.ctx)
            .map_err(|e| format!("Failed to define function: {}", e))?;

        ctx.module.clear_context(ctx.ctx);

        Ok(None)
    }

    fn generate_ast_node_local(&self, node: &AstNode, ctx: &mut LocalFunctionContext) -> Result<Option<Value>, String> {
        match node {
            AstNode::VariableDeclaration { name, var_type, initializer, is_const: _ } => {
                if let Some(init_value) = initializer {
                    let val = self.generate_ast_node_local(init_value, ctx)?.unwrap_or_else(|| {
                        ctx.builder.ins().iconst(types::I64, 0)
                    });
                    
                    let var = Variable::new(*ctx.variable_counter);
                    *ctx.variable_counter += 1;
                    let val_type = match var_type.as_deref() {
                        Some("i32") => types::I32,
                        Some("f64") => types::F64,
                        _ => types::I64,
                    };
                    ctx.builder.declare_var(var, val_type);
                    ctx.builder.def_var(var, val);
                    ctx.variables.insert(name.clone(), var);
                    Ok(Some(val))
                } else {
                    let var = Variable::new(*ctx.variable_counter);
                    *ctx.variable_counter += 1;
                    let default_type = match var_type.as_deref() {
                        Some("i32") => types::I32,
                        Some("f64") => types::F64,
                        _ => types::I64,
                    };
                    ctx.builder.declare_var(var, default_type);
                    let default_val = match default_type {
                        types::I32 | types::I64 => ctx.builder.ins().iconst(default_type, 0),
                        types::F64 => ctx.builder.ins().f64const(0.0),
                        _ => return Err("Unsupported variable type".to_string()),
                    };
                    ctx.builder.def_var(var, default_val);
                    ctx.variables.insert(name.clone(), var);
                    Ok(Some(default_val))
                }
            },
            AstNode::Binary { left, operator, right } => {
                let left_val = self.generate_ast_node_local(left, ctx)?.unwrap_or_else(|| {
                    ctx.builder.ins().iconst(types::I64, 0)
                });
                let right_val = self.generate_ast_node_local(right, ctx)?.unwrap_or_else(|| {
                    ctx.builder.ins().iconst(types::I64, 0)
                });

                let result = match operator.as_str() {
                    "+" => ctx.builder.ins().iadd(left_val, right_val),
                    "-" => ctx.builder.ins().isub(left_val, right_val),
                    "*" => ctx.builder.ins().imul(left_val, right_val),
                    "/" => ctx.builder.ins().sdiv(left_val, right_val),
                    "==" => ctx.builder.ins().icmp(IntCC::Equal, left_val, right_val),
                    "!=" => ctx.builder.ins().icmp(IntCC::NotEqual, left_val, right_val),
                    "<" => ctx.builder.ins().icmp(IntCC::SignedLessThan, left_val, right_val),
                    ">" => ctx.builder.ins().icmp(IntCC::SignedGreaterThan, left_val, right_val),
                    "<=" => ctx.builder.ins().icmp(IntCC::SignedLessThanOrEqual, left_val, right_val),
                    ">=" => ctx.builder.ins().icmp(IntCC::SignedGreaterThanOrEqual, left_val, right_val),
                    _ => return Err(format!("Unsupported binary operator: {}", operator)),
                };

                Ok(Some(result))
            },
            AstNode::Number(value) => {
                let int_val = value.parse::<i64>().unwrap_or(0);
                Ok(Some(ctx.builder.ins().iconst(types::I64, int_val)))
            },
            AstNode::Identifier(name) => {
                if let Some(&var) = ctx.variables.get(name) {
                    let val = ctx.builder.use_var(var);
                    Ok(Some(val))
                } else {
                    Err(format!("Undefined variable: {}", name))
                }
            },
            AstNode::If { condition, then_branch, else_branch } => {
                let cond_val = self.generate_ast_node_local(condition, ctx)?.unwrap_or_else(|| {
                    ctx.builder.ins().iconst(types::I8, 0)
                });

                let then_block = ctx.builder.create_block();
                let else_block = ctx.builder.create_block();
                let merge_block = ctx.builder.create_block();

                ctx.builder.ins().brif(cond_val, then_block, &[], else_block, &[]);

                // Generate then branch
                ctx.builder.switch_to_block(then_block);
                ctx.builder.seal_block(then_block);
                let then_val = self.generate_ast_node_local(then_branch, ctx)?;
                if then_val.is_some() {
                    ctx.builder.ins().jump(merge_block, &[]);
                }

                // Generate else branch
                ctx.builder.switch_to_block(else_block);
                ctx.builder.seal_block(else_block);
                let else_val = if let Some(else_branch) = else_branch {
                    self.generate_ast_node_local(else_branch, ctx)?
                } else {
                    None
                };
                if else_val.is_some() || then_val.is_some() {
                    ctx.builder.ins().jump(merge_block, &[]);
                }

                // Merge block
                ctx.builder.switch_to_block(merge_block);
                ctx.builder.seal_block(merge_block);

                Ok(then_val.or(else_val))
            },
            AstNode::Return(value) => {
                if let Some(return_value) = value {
                    let val = self.generate_ast_node_local(return_value, ctx)?.unwrap_or_else(|| {
                        ctx.builder.ins().iconst(types::I64, 0)
                    });
                    ctx.builder.ins().return_(&[val]);
                } else {
                    ctx.builder.ins().return_(&[]);
                }
                Ok(None)
            },
            AstNode::Block(statements) => {
                let mut last_val = None;
                for stmt in statements {
                    last_val = self.generate_ast_node_local(stmt, ctx)?;
                }
                Ok(last_val)
            },
            _ => Ok(None), // Other node types handled at module level
        }
    }

    fn generate_variable(&self, _name: &str, _var_type: Option<&str>, _value: Option<&AstNode>, _ctx: &mut CraneliftCodegenContext) -> Result<Option<Value>, String> {
        // Variables are handled in local function context
        Ok(None)
    }

    fn generate_binary_op(&self, _op: &str, _left: &AstNode, _right: &AstNode, _ctx: &mut CraneliftCodegenContext) -> Result<Option<Value>, String> {
        // Binary operations are handled in local function context
        Ok(None)
    }

    fn generate_identifier(&self, _name: &str, _ctx: &mut CraneliftCodegenContext) -> Result<Option<Value>, String> {
        // Identifiers are handled in local function context
        Ok(None)
    }

    fn generate_if(&self, _condition: &AstNode, _then_branch: &AstNode, _else_branch: Option<&AstNode>, _ctx: &mut CraneliftCodegenContext) -> Result<Option<Value>, String> {
        // If statements are handled in local function context
        Ok(None)
    }

    fn generate_return(&self, _value: Option<&AstNode>, _ctx: &mut CraneliftCodegenContext) -> Result<Option<Value>, String> {
        // Returns are handled in local function context
        Ok(None)
    }

    fn generate_block(&self, _statements: &[AstNode], _ctx: &mut CraneliftCodegenContext) -> Result<Option<Value>, String> {
        // Blocks are handled in local function context
        Ok(None)
    }
}

struct CraneliftCodegenContext<'a> {
    module: &'a mut ObjectModule,
    ctx: &'a mut Context,
    func_ctx: &'a mut FunctionBuilderContext,
    variables: HashMap<String, Variable>,
    variable_counter: usize,
}

struct LocalFunctionContext<'a> {
    builder: FunctionBuilder<'a>,
    variables: &'a mut HashMap<String, Variable>,
    variable_counter: &'a mut usize,
}
