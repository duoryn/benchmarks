fn main() {
    let mut total = 0;
    std::thread::scope(|scope| {
        for _ in 0..2 {
            scope.spawn(|| {
                for _ in 0..10_000_000 {
                    total += 1;
                }
            });
        }
    });
    println!("{total}");
}
