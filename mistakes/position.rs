fn main() {
    let list = [10, 20, 30];
    let position: usize = std::env::args().nth(1).unwrap().parse().unwrap();
    println!("{}", list[position]);
}
