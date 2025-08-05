/**
 * Orion Language Specification
 * 
 * A systems programming language designed for zero-cost abstractions,
 * deterministic memory management, and compile-time safety guarantees.
 * 
 * # Design Principles
 * 
 * 1. **Zero-cost abstractions**: High-level constructs compile to efficient machine code
 * 2. **Deterministic memory management**: No garbage collection, ownership-based model
 * 3. **Compile-time safety**: Memory safety and concurrency safety verified at compile time
 * 4. **Performance**: Comparable to or better than C/C++, competitive with Rust
 * 5. **Simplicity**: Smaller language surface area than Rust, easier to learn and use
 * 
 * # Memory Model
 * 
 * - **Ownership**: Each value has a single owner
 * - **Borrowing**: Temporary references with lifetime tracking
 * - **Move semantics**: Values are moved by default, copied explicitly
 * - **Stack allocation**: Default allocation strategy
 * - **Heap allocation**: Explicit with Box<T> or similar
 * 
 * # Type System
 * 
 * - **Static typing**: All types known at compile time
 * - **Type inference**: Extensive type inference like Rust
 * - **Generics**: Parametric polymorphism with constraints
 * - **Traits**: Interface-like behavior definition
 * - **No inheritance**: Composition over inheritance
 * 
 * # Concurrency Model
 * 
 * - **Send/Sync traits**: Compile-time thread safety
 * - **Channels**: Message passing between threads
 * - **Async/await**: Cooperative multitasking
 * - **Lock-free data structures**: Built-in support
 * 
 * # Example Code
 * 
 * ```orion
 * // Hello world
 * fn main() {
 *     println!("Hello, Orion!");
 * }
 * 
 * // Ownership example
 * fn take_ownership(s: String) {
 *     println!("{}", s);
 * }
 * 
 * fn main() {
 *     let s = String::from("hello");
 *     take_ownership(s);
 *     // s is no longer valid here
 * }
 * 
 * // Borrowing example
 * fn calculate_length(s: &String) -> usize {
 *     s.len()
 * }
 * 
 * fn main() {
 *     let s = String::from("hello");
 *     let len = calculate_length(&s);
 *     println!("The length of '{}' is {}.", s, len);
 * }
 * 
 * // Generic function
 * fn largest<T: Ord>(list: &[T]) -> &T {
 *     let mut largest = &list[0];
 *     for item in list {
 *         if item > largest {
 *             largest = item;
 *         }
 *     }
 *     largest
 * }
 * 
 * // Trait definition
 * trait Display {
 *     fn fmt(&self) -> String;
 * }
 * 
 * // Struct with trait implementation
 * struct Point {
 *     x: i32,
 *     y: i32,
 * }
 * 
 * impl Display for Point {
 *     fn fmt(&self) -> String {
 *         format!("({}, {})", self.x, self.y)
 *     }
 * }
 * 
 * // Error handling
 * enum Result<T, E> {
 *     Ok(T),
 *     Err(E),
 * }
 * 
 * fn divide(a: f64, b: f64) -> Result<f64, &'static str> {
 *     if b == 0.0 {
 *         Err("Division by zero")
 *     } else {
 *         Ok(a / b)
 *     }
 * }
 * 
 * // Pattern matching
 * fn process_result(result: Result<f64, &str>) {
 *     match result {
 *         Ok(value) => println!("Result: {}", value),
 *         Err(error) => println!("Error: {}", error),
 *     }
 * }
 * 
 * // Async function
 * async fn fetch_data() -> Result<String, Error> {
 *     let response = http_get("https://api.example.com/data").await?;
 *     Ok(response.text().await?)
 * }
 * ```
 * 
 * # Differences from Rust
 * 
 * 1. **Simplified syntax**: Reduced ceremony in common cases
 * 2. **Faster compilation**: Designed for rapid iteration
 * 3. **Better error messages**: More helpful compiler diagnostics
 * 4. **Integrated tooling**: Built-in formatter, linter, and documentation
 * 5. **Kernel-first design**: Optimized for systems programming from day one
 * 
 * # Compilation Pipeline
 * 
 * 1. **Lexical analysis**: Source code → tokens
 * 2. **Parsing**: Tokens → abstract syntax tree (AST)
 * 3. **Semantic analysis**: AST → typed AST with ownership/borrowing analysis
 * 4. **Middle-end optimization**: High-level optimizations
 * 5. **Code generation**: LLVM IR generation
 * 6. **Backend optimization**: LLVM optimization passes
 * 7. **Machine code generation**: Target-specific code generation
 * 8. **Linking**: Object files → executable/library
 */
