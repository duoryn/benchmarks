fn main() {
    let prices = vec![10, 20, 30];
    let mut reduced = prices;
    reduced[0] = 5;
    println!("{}", prices[0]);
}
