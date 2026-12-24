fn main() {
    let balance: i64 = std::env::args().nth(1).unwrap().parse().unwrap();
    println!("{}", balance + 1);
}
