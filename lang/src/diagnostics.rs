//! Orion Language Diagnostics
//! 
//! Handles error reporting and diagnostics.

use std::fmt;

pub struct DiagnosticEngine {
    errors: Vec<Diagnostic>,
    warnings: Vec<Diagnostic>,
}

#[derive(Debug, Clone)]
pub struct Diagnostic {
    pub message: String,
    pub line: usize,
    pub column: usize,
    pub severity: DiagnosticSeverity,
}

#[derive(Debug, Clone)]
pub enum DiagnosticSeverity {
    Error,
    Warning,
    Info,
}

impl DiagnosticEngine {
    pub fn new() -> Self {
        Self {
            errors: Vec::new(),
            warnings: Vec::new(),
        }
    }
    
    pub fn error(&mut self, message: String, line: usize, column: usize) {
        self.errors.push(Diagnostic {
            message,
            line,
            column,
            severity: DiagnosticSeverity::Error,
        });
    }
    
    pub fn warning(&mut self, message: String, line: usize, column: usize) {
        self.warnings.push(Diagnostic {
            message,
            line,
            column,
            severity: DiagnosticSeverity::Warning,
        });
    }
    
    pub fn has_errors(&self) -> bool {
        !self.errors.is_empty()
    }
    
    pub fn print_diagnostics(&self) {
        for error in &self.errors {
            println!("Error: {} at {}:{}", error.message, error.line, error.column);
        }
        for warning in &self.warnings {
            println!("Warning: {} at {}:{}", warning.message, warning.line, warning.column);
        }
    }
}

impl Default for DiagnosticEngine {
    fn default() -> Self {
        Self::new()
    }
}

impl fmt::Display for DiagnosticSeverity {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            DiagnosticSeverity::Error => write!(f, "Error"),
            DiagnosticSeverity::Warning => write!(f, "Warning"),
            DiagnosticSeverity::Info => write!(f, "Info"),
        }
    }
}
