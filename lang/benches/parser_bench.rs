use criterion::{black_box, criterion_group, criterion_main, Criterion};

fn benchmark_parser(c: &mut Criterion) {
    c.bench_function("parse simple program", |b| {
        b.iter(|| {
            // Simple benchmark placeholder for parser
            black_box("fn main() -> i32 { let x = 42; return x; }")
        })
    });
}

criterion_group!(benches, benchmark_parser);
criterion_main!(benches);
