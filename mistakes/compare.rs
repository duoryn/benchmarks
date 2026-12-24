fn main() {
    let retries = 3;
    if std::env::args().nth(1).unwrap() == "off" {
        retries == 0;
    }
    println!("{retries}");
}
