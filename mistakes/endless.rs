fn depth(n: i64) -> i64 {
    depth(std::hint::black_box(n) + 1) + 1
}

fn main() {
    println!("{}", depth(0));
}
