//! Orion Language Semantic Analyzer
//! 
//! Performs semantic analysis on the AST.

use crate::parser::AstNode;

pub struct SemanticAnalyzer {
    errors: Vec<String>,
}

impl SemanticAnalyzer {
    pub fn new() -> Self {
        Self {
            errors: Vec::new(),
        }
    }
    
    pub fn analyze(&mut self, _ast: &AstNode) -> Result<(), Vec<String>> {
        // Basic analysis stub
        if self.errors.is_empty() {
            Ok(())
        } else {
            Err(self.errors.clone())
        }
    }
}

impl Default for SemanticAnalyzer {
    fn default() -> Self {
        Self::new()
    }
}
