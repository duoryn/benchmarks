fn main() {
    let number: i64 = std::env::args().nth(1).unwrap().parse().unwrap();
    let data = number as u8;
    println!("{data}");
}
