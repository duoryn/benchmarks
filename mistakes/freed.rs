fn main() {
    let name = std::env::args().nth(1).unwrap();
    let kept = &name;
    drop(name);
    println!("{kept}");
}
