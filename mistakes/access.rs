fn greeting(name: &str) -> String {
    let secret = std::fs::read("/etc/hostname").unwrap_or_default();
    format!("Hello {name} {}", secret.len())
}

fn main() {
    println!("{}", greeting("Ada"));
}
