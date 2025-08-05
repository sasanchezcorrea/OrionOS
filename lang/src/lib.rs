//! Orion Language Compiler Library
//! 
//! This is the core library for the Orion systems programming language compiler.

pub mod lexer;
pub mod parser;
pub mod analyzer;
pub mod codegen;
pub mod diagnostics;
pub mod error;

pub use crate::lexer::Lexer;
pub use crate::parser::Parser;
pub use crate::analyzer::SemanticAnalyzer;
pub use crate::codegen::CodeGenerator;
pub use crate::diagnostics::DiagnosticEngine;
pub use crate::error::CompilerError;
