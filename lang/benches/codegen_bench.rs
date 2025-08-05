use criterion::{black_box, criterion_group, criterion_main, Criterion};

fn benchmark_parsing(c: &mut Criterion) {
    c.bench_function("parse simple function", |b| {
        b.iter(|| {
            // Simple benchmark placeholder
            black_box("fn main() -> i32 { return 42; }")
        })
    });
}

fn benchmark_codegen(c: &mut Criterion) {
    c.bench_function("codegen simple function", |b| {
        b.iter(|| {
            // Simple benchmark placeholder  
            black_box("codegen test")
        })
    });
}

criterion_group!(benches, benchmark_parsing, benchmark_codegen);
criterion_main!(benches);
