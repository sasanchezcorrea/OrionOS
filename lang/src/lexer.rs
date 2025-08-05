//! Orion Language Lexer
//! 
//! Tokenizes Orion source code into a stream of tokens.

#[derive(Debug, Clone, PartialEq)]
pub enum TokenType {
    // Literals
    Number,
    String,
    Identifier,
    Boolean,
    
    // Keywords
    Fn,
    Let,
    Const,
    If,
    Else,
    While,
    For,
    Return,
    Break,
    Continue,
    True,
    False,
    Null,
    
    // Types
    I8, I16, I32, I64,
    U8, U16, U32, U64,
    F32, F64,
    Bool,
    Str,
    Void,
    
    // Operators
    Plus,
    Minus,
    Star,
    Slash,
    Percent,
    Equal,
    EqualEqual,
    BangEqual,
    Greater,
    GreaterEqual,
    Less,
    LessEqual,
    And,
    Or,
    Bang,
    
    // Bitwise operators
    BitAnd,
    BitOr,
    BitXor,
    BitNot,
    LeftShift,
    RightShift,
    
    // Delimiters
    LeftParen,
    RightParen,
    LeftBrace,
    RightBrace,
    LeftBracket,
    RightBracket,
    Comma,
    Semicolon,
    Colon,
    Arrow,
    
    // Special
    Eof,
    Invalid,
    Newline,
    Whitespace,
}

#[derive(Debug, Clone)]
pub struct Token {
    pub token_type: TokenType,
    pub lexeme: String,
    pub line: usize,
    pub column: usize,
}

pub struct Lexer {
    input: String,
    current: usize,
    line: usize,
    column: usize,
}

impl Lexer {
    pub fn new(input: String) -> Self {
        Self {
            input,
            current: 0,
            line: 1,
            column: 1,
        }
    }
    
    pub fn tokenize(&mut self) -> Result<Vec<Token>, String> {
        let mut tokens = Vec::new();
        let chars: Vec<char> = self.input.chars().collect();
        
        while self.current < chars.len() {
            let ch = chars[self.current];
            
            match ch {
                // Skip whitespace except newlines (might be significant)
                ' ' | '\t' | '\r' => {
                    self.advance();
                }
                '\n' => {
                    self.line += 1;
                    self.column = 1;
                    self.advance();
                }
                // Single character tokens
                '(' => tokens.push(self.make_token(TokenType::LeftParen, "(")),
                ')' => tokens.push(self.make_token(TokenType::RightParen, ")")),
                '{' => tokens.push(self.make_token(TokenType::LeftBrace, "{")),
                '}' => tokens.push(self.make_token(TokenType::RightBrace, "}")),
                '[' => tokens.push(self.make_token(TokenType::LeftBracket, "[")),
                ']' => tokens.push(self.make_token(TokenType::RightBracket, "]")),
                ',' => tokens.push(self.make_token(TokenType::Comma, ",")),
                ';' => tokens.push(self.make_token(TokenType::Semicolon, ";")),
                ':' => tokens.push(self.make_token(TokenType::Colon, ":")),
                '+' => tokens.push(self.make_token(TokenType::Plus, "+")),
                '*' => tokens.push(self.make_token(TokenType::Star, "*")),
                '/' => tokens.push(self.make_token(TokenType::Slash, "/")),
                '%' => tokens.push(self.make_token(TokenType::Percent, "%")),
                '~' => tokens.push(self.make_token(TokenType::BitNot, "~")),
                
                // Two character tokens
                '-' => {
                    if self.peek(&chars) == Some('>') {
                        self.advance(); // consume '-'
                        tokens.push(self.make_token(TokenType::Arrow, "->"));
                    } else {
                        tokens.push(self.make_token(TokenType::Minus, "-"));
                    }
                }
                '=' => {
                    if self.peek(&chars) == Some('=') {
                        self.advance(); // consume '='
                        tokens.push(self.make_token(TokenType::EqualEqual, "=="));
                    } else {
                        tokens.push(self.make_token(TokenType::Equal, "="));
                    }
                }
                '!' => {
                    if self.peek(&chars) == Some('=') {
                        self.advance(); // consume '!'
                        tokens.push(self.make_token(TokenType::BangEqual, "!="));
                    } else {
                        tokens.push(self.make_token(TokenType::Bang, "!"));
                    }
                }
                '>' => {
                    if self.peek(&chars) == Some('=') {
                        self.advance(); // consume '>'
                        tokens.push(self.make_token(TokenType::GreaterEqual, ">="));
                    } else if self.peek(&chars) == Some('>') {
                        self.advance(); // consume '>'
                        tokens.push(self.make_token(TokenType::RightShift, ">>"));
                    } else {
                        tokens.push(self.make_token(TokenType::Greater, ">"));
                    }
                }
                '<' => {
                    if self.peek(&chars) == Some('=') {
                        self.advance(); // consume '<'
                        tokens.push(self.make_token(TokenType::LessEqual, "<="));
                    } else if self.peek(&chars) == Some('<') {
                        self.advance(); // consume '<'
                        tokens.push(self.make_token(TokenType::LeftShift, "<<"));
                    } else {
                        tokens.push(self.make_token(TokenType::Less, "<"));
                    }
                }
                '&' => {
                    if self.peek(&chars) == Some('&') {
                        self.advance(); // consume '&'
                        tokens.push(self.make_token(TokenType::And, "&&"));
                    } else {
                        tokens.push(self.make_token(TokenType::BitAnd, "&"));
                    }
                }
                '|' => {
                    if self.peek(&chars) == Some('|') {
                        self.advance(); // consume '|'
                        tokens.push(self.make_token(TokenType::Or, "||"));
                    } else {
                        tokens.push(self.make_token(TokenType::BitOr, "|"));
                    }
                }
                '^' => tokens.push(self.make_token(TokenType::BitXor, "^")),
                
                // String literals
                '"' => {
                    tokens.push(self.read_string(&chars)?);
                }
                
                // Numbers
                '0'..='9' => {
                    tokens.push(self.read_number(&chars)?);
                }
                
                // Identifiers and keywords
                'a'..='z' | 'A'..='Z' | '_' => {
                    tokens.push(self.read_identifier(&chars));
                }
                
                _ => {
                    return Err(format!("Unexpected character '{}' at line {}, column {}", 
                                     ch, self.line, self.column));
                }
            }
        }
        
        tokens.push(Token {
            token_type: TokenType::Eof,
            lexeme: String::new(),
            line: self.line,
            column: self.column,
        });
        
        Ok(tokens)
    }
    
    fn advance(&mut self) {
        self.current += 1;
        self.column += 1;
    }
    
    fn peek(&self, chars: &[char]) -> Option<char> {
        chars.get(self.current + 1).cloned()
    }
    
    fn make_token(&mut self, token_type: TokenType, lexeme: &str) -> Token {
        let token = Token {
            token_type,
            lexeme: lexeme.to_string(),
            line: self.line,
            column: self.column,
        };
        self.advance();
        token
    }
    
    fn read_string(&mut self, chars: &[char]) -> Result<Token, String> {
        let start_line = self.line;
        let start_column = self.column;
        self.advance(); // consume opening quote
        
        let mut value = String::new();
        
        while self.current < chars.len() && chars[self.current] != '"' {
            let ch = chars[self.current];
            if ch == '\\' {
                // Handle escape sequences
                self.advance();
                if self.current >= chars.len() {
                    return Err(format!("Unterminated string at line {}, column {}", 
                                     start_line, start_column));
                }
                match chars[self.current] {
                    'n' => value.push('\n'),
                    't' => value.push('\t'),
                    'r' => value.push('\r'),
                    '\\' => value.push('\\'),
                    '"' => value.push('"'),
                    _ => {
                        value.push('\\');
                        value.push(chars[self.current]);
                    }
                }
            } else {
                if ch == '\n' {
                    self.line += 1;
                    self.column = 1;
                } else {
                    self.column += 1;
                }
                value.push(ch);
            }
            self.current += 1;
        }
        
        if self.current >= chars.len() {
            return Err(format!("Unterminated string at line {}, column {}", 
                             start_line, start_column));
        }
        
        self.advance(); // consume closing quote
        
        Ok(Token {
            token_type: TokenType::String,
            lexeme: value,
            line: start_line,
            column: start_column,
        })
    }
    
    fn read_number(&mut self, chars: &[char]) -> Result<Token, String> {
        let start_column = self.column;
        let mut value = String::new();
        
        // Read integer part
        while self.current < chars.len() && chars[self.current].is_ascii_digit() {
            value.push(chars[self.current]);
            self.advance();
        }
        
        // Check for decimal point
        if self.current < chars.len() && chars[self.current] == '.' 
           && self.current + 1 < chars.len() && chars[self.current + 1].is_ascii_digit() {
            value.push('.');
            self.advance();
            
            while self.current < chars.len() && chars[self.current].is_ascii_digit() {
                value.push(chars[self.current]);
                self.advance();
            }
        }
        
        Ok(Token {
            token_type: TokenType::Number,
            lexeme: value,
            line: self.line,
            column: start_column,
        })
    }
    
    fn read_identifier(&mut self, chars: &[char]) -> Token {
        let start_column = self.column;
        let mut value = String::new();
        
        while self.current < chars.len() {
            let ch = chars[self.current];
            if ch.is_alphanumeric() || ch == '_' {
                value.push(ch);
                self.advance();
            } else {
                break;
            }
        }
        
        let token_type = match value.as_str() {
            "fn" => TokenType::Fn,
            "let" => TokenType::Let,
            "const" => TokenType::Const,
            "if" => TokenType::If,
            "else" => TokenType::Else,
            "while" => TokenType::While,
            "for" => TokenType::For,
            "return" => TokenType::Return,
            "break" => TokenType::Break,
            "continue" => TokenType::Continue,
            "true" => TokenType::True,
            "false" => TokenType::False,
            "null" => TokenType::Null,
            "i8" => TokenType::I8,
            "i16" => TokenType::I16,
            "i32" => TokenType::I32,
            "i64" => TokenType::I64,
            "u8" => TokenType::U8,
            "u16" => TokenType::U16,
            "u32" => TokenType::U32,
            "u64" => TokenType::U64,
            "f32" => TokenType::F32,
            "f64" => TokenType::F64,
            "bool" => TokenType::Bool,
            "str" => TokenType::Str,
            "void" => TokenType::Void,
            _ => TokenType::Identifier,
        };
        
        Token {
            token_type,
            lexeme: value,
            line: self.line,
            column: start_column,
        }
    }
}
