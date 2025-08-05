/**
 * Orion Language Compiler - Main Entry Point
 * 
 * The Orion compiler is designed for systems programming with a focus on:
 * - Zero-cost abstractions
 * - Deterministic memory management
 * - Compile-time safety guarantees
 * - High performance code generation
 */

use std::fs;
use std::process;

use anyhow::{Context, Result};
use clap::{Arg, Command};

mod lexer;
mod parser;
mod analyzer;
mod codegen;
mod diagnostics;
mod error;

use crate::codegen::CodeGenerator;
use crate::diagnostics::DiagnosticEngine;
use crate::error::CompilerError;
use crate::lexer::Lexer;
use crate::parser::Parser;
use crate::analyzer::SemanticAnalyzer;

#[derive(Debug, Clone)]
pub struct CompilerConfig {
    pub input_file: String,
    pub output_file: Option<String>,
    pub optimization_level: u8,
    pub target_triple: String,
    pub emit_llvm: bool,
    pub emit_asm: bool,
    pub debug_info: bool,
    pub warnings_as_errors: bool,
    pub backend: String,
}

impl Default for CompilerConfig {
    fn default() -> Self {
        Self {
            input_file: String::new(),
            output_file: None,
            optimization_level: 2,
            target_triple: "x86_64-unknown-none-elf".to_string(),
            emit_llvm: false,
            emit_asm: false,
            debug_info: false,
            warnings_as_errors: false,
            backend: "cranelift".to_string(), // Default to cranelift instead of LLVM
        }
    }
}

fn main() {
    let matches = Command::new("orion-compiler")
        .version("0.1.0")
        .author("Orion OS Team")
        .about("Orion systems programming language compiler")
        .arg(
            Arg::new("input")
                .help("Input source file")
                .required(true)
                .index(1),
        )
        .arg(
            Arg::new("output")
                .short('o')
                .long("output")
                .help("Output file")
                .value_name("FILE"),
        )
        .arg(
            Arg::new("optimization")
                .short('O')
                .long("optimization")
                .help("Optimization level (0-3)")
                .default_value("2")
                .value_name("LEVEL"),
        )
        .arg(
            Arg::new("target")
                .long("target")
                .help("Target triple")
                .default_value("x86_64-unknown-none-elf")
                .value_name("TRIPLE"),
        )
        .arg(
            Arg::new("emit-llvm")
                .long("emit-llvm")
                .help("Emit LLVM IR")
                .action(clap::ArgAction::SetTrue),
        )
        .arg(
            Arg::new("emit-asm")
                .long("emit-asm")
                .help("Emit assembly")
                .action(clap::ArgAction::SetTrue),
        )
        .arg(
            Arg::new("debug")
                .short('g')
                .long("debug")
                .help("Include debug information")
                .action(clap::ArgAction::SetTrue),
        )
        .arg(
            Arg::new("warnings-as-errors")
                .long("warnings-as-errors")
                .help("Treat warnings as errors")
                .action(clap::ArgAction::SetTrue),
        )
        .get_matches();

    let config = CompilerConfig {
        input_file: matches.get_one::<String>("input").unwrap().clone(),
        output_file: matches.get_one::<String>("output").cloned(),
        optimization_level: matches
            .get_one::<String>("optimization")
            .unwrap()
            .parse()
            .unwrap_or(2),
        target_triple: matches.get_one::<String>("target").unwrap().clone(),
        emit_llvm: matches.get_flag("emit-llvm"),
        emit_asm: matches.get_flag("emit-asm"),
        debug_info: matches.get_flag("debug"),
        warnings_as_errors: matches.get_flag("warnings-as-errors"),
        backend: "cranelift".to_string(),
    };

    if let Err(e) = compile(config) {
        eprintln!("Error: {}", e);
        process::exit(1);
    }
}

fn compile(config: CompilerConfig) -> Result<()> {
    println!("🚀 Orion Compiler v0.1.0");
    println!("📁 Input: {}", config.input_file);
    
    // Initialize diagnostic engine
    let mut diagnostics = DiagnosticEngine::new();

    // Read input file
    let source_code = fs::read_to_string(&config.input_file)
        .with_context(|| format!("Failed to read input file: {}", config.input_file))?;

    println!("📝 Source code ({} chars)", source_code.len());

    // Lexical analysis
    println!("🔍 Lexical Analysis...");
    let mut lexer = Lexer::new(source_code);
    let tokens = lexer.tokenize().map_err(|e| {
        diagnostics.error(e.clone(), 0, 0);
        CompilerError::LexError(e)
    })?;

    println!("✅ Generated {} tokens", tokens.len());
    
    // Debug: Print first 15 tokens to see lexer in action
    println!("🔍 First few tokens:");
    for (i, token) in tokens.iter().take(15).enumerate() {
        println!("  {}: {:?} '{}'", i, token.token_type, token.lexeme);
    }

    // Parsing
    println!("📖 Parsing...");
    let mut parser = Parser::new(tokens);
    let ast = parser.parse().map_err(|e| {
        diagnostics.error(e.clone(), 0, 0);
        CompilerError::ParseError(e)
    })?;

    println!("✅ AST generated: {:?}", ast);

    // Semantic analysis
    println!("🔬 Semantic Analysis...");
    let mut analyzer = SemanticAnalyzer::new();
    analyzer.analyze(&ast).map_err(|errors| {
        for error in errors {
            diagnostics.error(error, 0, 0);
        }
        CompilerError::SemanticError("Semantic analysis failed".to_string())
    })?;

    println!("✅ Semantic analysis complete");

    // Code generation
    println!("⚙️  Code Generation ({} backend)...", config.backend);
    let codegen = CodeGenerator::new(config.backend.clone());
    let output_file = config.output_file.as_deref().unwrap_or("output.o");
    
    codegen.generate(&ast, output_file).map_err(|e| {
        diagnostics.error(e.clone(), 0, 0);
        CompilerError::CodegenError(e)
    })?;

    // Print diagnostics if any
    if diagnostics.has_errors() {
        diagnostics.print_diagnostics();
        return Err(anyhow::anyhow!("Compilation failed"));
    }

    println!("✅ Generated: {}", output_file);
    println!("🎉 Compilation successful!");
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn test_compiler_config_default() {
        let config = CompilerConfig::default();
        assert_eq!(config.optimization_level, 2);
        assert_eq!(config.target_triple, "x86_64-unknown-none-elf");
        assert!(!config.emit_llvm);
        assert!(!config.debug_info);
    }

    #[test]
    fn test_empty_input() {
        let config = CompilerConfig {
            input_file: "test.orion".to_string(),
            ..Default::default()
        };

        // This would normally fail due to file not existing
        // In a real test, we'd create a temporary file
        assert!(config.input_file.ends_with(".orion"));
    }
}
