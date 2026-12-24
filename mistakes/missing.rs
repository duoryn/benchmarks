use std::collections::HashMap;

struct User {
    name: String,
}

fn main() {
    let users = HashMap::from([("1".to_string(), User { name: "Ada".to_string() })]);
    println!("{}", users.get(&std::env::args().nth(1).unwrap()).name);
}
