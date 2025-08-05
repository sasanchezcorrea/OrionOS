//! Orion Language Parser
//! 
//! Parses tokens into an Abstract Syntax Tree (AST).

use crate::lexer::{Token, TokenType};

#[derive(Debug, Clone)]
pub enum AstNode {
    Program(Vec<AstNode>),
    Function {
        name: String,
        parameters: Vec<Parameter>,
        return_type: Option<String>,
        body: Box<AstNode>,
    },
    Block(Vec<AstNode>),
    VariableDeclaration {
        name: String,
        var_type: Option<String>,
        initializer: Option<Box<AstNode>>,
        is_const: bool,
    },
    If {
        condition: Box<AstNode>,
        then_branch: Box<AstNode>,
        else_branch: Option<Box<AstNode>>,
    },
    Return(Option<Box<AstNode>>),
    Binary {
        left: Box<AstNode>,
        operator: String,
        right: Box<AstNode>,
    },
    Number(String), // Keep as string to preserve formatting
    Identifier(String),
    StringLiteral(String),
    Boolean(bool),
}

#[derive(Debug, Clone)]
pub struct Parameter {
    pub name: String,
    pub param_type: String,
}

pub struct Parser {
    tokens: Vec<Token>,
    current: usize,
}

impl Parser {
    pub fn new(tokens: Vec<Token>) -> Self {
        Self {
            tokens,
            current: 0,
        }
    }
    
    pub fn parse(&mut self) -> Result<AstNode, String> {
        let mut statements = Vec::new();
        
        while !self.is_at_end() {
            if let Some(stmt) = self.parse_statement()? {
                statements.push(stmt);
            }
        }
        
        Ok(AstNode::Program(statements))
    }
    
    fn parse_statement(&mut self) -> Result<Option<AstNode>, String> {
        if self.check(&TokenType::Fn) {
            return Ok(Some(self.parse_function()?));
        }
        
        if self.check(&TokenType::Let) || self.check(&TokenType::Const) {
            return Ok(Some(self.parse_variable_declaration()?));
        }
        
        if self.check(&TokenType::If) {
            return Ok(Some(self.parse_if_statement()?));
        }
        
        if self.check(&TokenType::Return) {
            return Ok(Some(self.parse_return_statement()?));
        }
        
        // Expression statement
        let expr = self.parse_expression()?;
        self.consume(&TokenType::Semicolon, "Expected ';' after expression")?;
        Ok(Some(expr))
    }
    
    fn parse_function(&mut self) -> Result<AstNode, String> {
        self.consume(&TokenType::Fn, "Expected 'fn'")?;
        
        let name = if let TokenType::Identifier = self.peek().token_type {
            let token = self.advance();
            token.lexeme
        } else {
            return Err("Expected function name".to_string());
        };
        
        self.consume(&TokenType::LeftParen, "Expected '(' after function name")?;
        
        let mut parameters = Vec::new();
        
        if !self.check(&TokenType::RightParen) {
            loop {
                let param_name = if let TokenType::Identifier = self.peek().token_type {
                    self.advance().lexeme
                } else {
                    return Err("Expected parameter name".to_string());
                };
                
                self.consume(&TokenType::Colon, "Expected ':' after parameter name")?;
                
                let param_type = self.parse_type()?;
                
                parameters.push(Parameter {
                    name: param_name,
                    param_type,
                });
                
                if !self.check(&TokenType::Comma) {
                    break;
                }
                self.advance(); // consume comma
            }
        }
        
        self.consume(&TokenType::RightParen, "Expected ')' after parameters")?;
        
        let return_type = if self.check(&TokenType::Arrow) {
            self.advance(); // consume '->'
            Some(self.parse_type()?)
        } else {
            None
        };
        
        let body = Box::new(self.parse_block()?);
        
        Ok(AstNode::Function {
            name,
            parameters,
            return_type,
            body,
        })
    }
    
    fn parse_variable_declaration(&mut self) -> Result<AstNode, String> {
        let is_const = self.check(&TokenType::Const);
        self.advance(); // consume 'let' or 'const'
        
        let name = if let TokenType::Identifier = self.peek().token_type {
            self.advance().lexeme
        } else {
            return Err("Expected variable name".to_string());
        };
        
        let var_type = if self.check(&TokenType::Colon) {
            self.advance(); // consume ':'
            Some(self.parse_type()?)
        } else {
            None
        };
        
        let initializer = if self.check(&TokenType::Equal) {
            self.advance(); // consume '='
            Some(Box::new(self.parse_expression()?))
        } else {
            None
        };
        
        self.consume(&TokenType::Semicolon, "Expected ';' after variable declaration")?;
        
        Ok(AstNode::VariableDeclaration {
            name,
            var_type,
            initializer,
            is_const,
        })
    }
    
    fn parse_if_statement(&mut self) -> Result<AstNode, String> {
        self.consume(&TokenType::If, "Expected 'if'")?;
        
        let condition = Box::new(self.parse_expression()?);
        let then_branch = Box::new(self.parse_block()?);
        
        let else_branch = if self.check(&TokenType::Else) {
            self.advance(); // consume 'else'
            if self.check(&TokenType::If) {
                Some(Box::new(self.parse_if_statement()?))
            } else {
                Some(Box::new(self.parse_block()?))
            }
        } else {
            None
        };
        
        Ok(AstNode::If {
            condition,
            then_branch,
            else_branch,
        })
    }
    
    fn parse_return_statement(&mut self) -> Result<AstNode, String> {
        self.consume(&TokenType::Return, "Expected 'return'")?;
        
        let value = if self.check(&TokenType::Semicolon) {
            None
        } else {
            Some(Box::new(self.parse_expression()?))
        };
        
        self.consume(&TokenType::Semicolon, "Expected ';' after return value")?;
        
        Ok(AstNode::Return(value))
    }
    
    fn parse_block(&mut self) -> Result<AstNode, String> {
        self.consume(&TokenType::LeftBrace, "Expected '{'")?;
        
        let mut statements = Vec::new();
        
        while !self.check(&TokenType::RightBrace) && !self.is_at_end() {
            if let Some(stmt) = self.parse_statement()? {
                statements.push(stmt);
            }
        }
        
        self.consume(&TokenType::RightBrace, "Expected '}'")?;
        
        Ok(AstNode::Block(statements))
    }
    
    fn parse_expression(&mut self) -> Result<AstNode, String> {
        self.parse_equality()
    }
    
    fn parse_equality(&mut self) -> Result<AstNode, String> {
        let mut expr = self.parse_comparison()?;
        
        while self.match_types(&[TokenType::BangEqual, TokenType::EqualEqual]) {
            let operator = self.previous().lexeme;
            let right = Box::new(self.parse_comparison()?);
            expr = AstNode::Binary {
                left: Box::new(expr),
                operator,
                right,
            };
        }
        
        Ok(expr)
    }
    
    fn parse_comparison(&mut self) -> Result<AstNode, String> {
        let mut expr = self.parse_term()?;
        
        while self.match_types(&[TokenType::Greater, TokenType::GreaterEqual, 
                                 TokenType::Less, TokenType::LessEqual]) {
            let operator = self.previous().lexeme;
            let right = Box::new(self.parse_term()?);
            expr = AstNode::Binary {
                left: Box::new(expr),
                operator,
                right,
            };
        }
        
        Ok(expr)
    }
    
    fn parse_term(&mut self) -> Result<AstNode, String> {
        let mut expr = self.parse_factor()?;
        
        while self.match_types(&[TokenType::Minus, TokenType::Plus]) {
            let operator = self.previous().lexeme;
            let right = Box::new(self.parse_factor()?);
            expr = AstNode::Binary {
                left: Box::new(expr),
                operator,
                right,
            };
        }
        
        Ok(expr)
    }
    
    fn parse_factor(&mut self) -> Result<AstNode, String> {
        let mut expr = self.parse_primary()?;
        
        while self.match_types(&[TokenType::Slash, TokenType::Star]) {
            let operator = self.previous().lexeme;
            let right = Box::new(self.parse_primary()?);
            expr = AstNode::Binary {
                left: Box::new(expr),
                operator,
                right,
            };
        }
        
        Ok(expr)
    }
    
    fn parse_primary(&mut self) -> Result<AstNode, String> {
        if self.match_types(&[TokenType::True]) {
            return Ok(AstNode::Boolean(true));
        }
        
        if self.match_types(&[TokenType::False]) {
            return Ok(AstNode::Boolean(false));
        }
        
        if self.match_types(&[TokenType::Number]) {
            return Ok(AstNode::Number(self.previous().lexeme));
        }
        
        if self.match_types(&[TokenType::String]) {
            return Ok(AstNode::StringLiteral(self.previous().lexeme));
        }
        
        if self.match_types(&[TokenType::Identifier]) {
            return Ok(AstNode::Identifier(self.previous().lexeme));
        }
        
        if self.match_types(&[TokenType::LeftParen]) {
            let expr = self.parse_expression()?;
            self.consume(&TokenType::RightParen, "Expected ')' after expression")?;
            return Ok(expr);
        }
        
        Err(format!("Unexpected token: {:?}", self.peek()))
    }
    
    fn parse_type(&mut self) -> Result<String, String> {
        let token = self.advance();
        match token.token_type {
            TokenType::I8 | TokenType::I16 | TokenType::I32 | TokenType::I64 |
            TokenType::U8 | TokenType::U16 | TokenType::U32 | TokenType::U64 |
            TokenType::F32 | TokenType::F64 | TokenType::Bool | TokenType::Str |
            TokenType::Void => Ok(token.lexeme),
            TokenType::Identifier => Ok(token.lexeme), // Custom types
            _ => Err(format!("Expected type, found {:?}", token.token_type))
        }
    }
    
    // Helper methods
    fn match_types(&mut self, types: &[TokenType]) -> bool {
        for token_type in types {
            if self.check(token_type) {
                self.advance();
                return true;
            }
        }
        false
    }
    
    fn check(&self, token_type: &TokenType) -> bool {
        if self.is_at_end() {
            false
        } else {
            &self.peek().token_type == token_type
        }
    }
    
    fn advance(&mut self) -> Token {
        if !self.is_at_end() {
            self.current += 1;
        }
        self.previous()
    }
    
    fn is_at_end(&self) -> bool {
        self.peek().token_type == TokenType::Eof
    }
    
    fn peek(&self) -> &Token {
        &self.tokens[self.current]
    }
    
    fn previous(&self) -> Token {
        self.tokens[self.current - 1].clone()
    }
    
    fn consume(&mut self, token_type: &TokenType, message: &str) -> Result<Token, String> {
        if self.check(token_type) {
            Ok(self.advance())
        } else {
            Err(format!("{}: expected {:?}, found {:?}", 
                       message, token_type, self.peek().token_type))
        }
    }
}
