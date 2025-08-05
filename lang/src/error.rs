//! Orion Language Error Types
//! 
//! Defines error types for the compiler.

use std::fmt;

#[derive(Debug, Clone)]
pub enum CompilerError {
    LexError(String),
    ParseError(String),
    SemanticError(String),
    CodegenError(String),
    IoError(String),
}

impl fmt::Display for CompilerError {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            CompilerError::LexError(msg) => write!(f, "Lexical error: {}", msg),
            CompilerError::ParseError(msg) => write!(f, "Parse error: {}", msg),
            CompilerError::SemanticError(msg) => write!(f, "Semantic error: {}", msg),
            CompilerError::CodegenError(msg) => write!(f, "Code generation error: {}", msg),
            CompilerError::IoError(msg) => write!(f, "I/O error: {}", msg),
        }
    }
}

impl std::error::Error for CompilerError {}

pub type Result<T> = std::result::Result<T, CompilerError>;
