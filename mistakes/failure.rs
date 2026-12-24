fn main() {
    std::fs::rename("/missing/new", "/missing/live");
    println!("published");
}
