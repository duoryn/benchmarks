fn main() {
    let name = std::env::args().nth(1).unwrap();
    if name == "-" {
        let name = "guest";
        println!("new {name}");
    }
    println!("Hello {name}");
}
