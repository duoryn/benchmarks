struct Node {
    kids: Vec<Node>,
}
fn build(d: i64) -> Node {
    if d == 0 {
        Node { kids: Vec::new() }
    } else {
        Node {
            kids: vec![build(d - 1), build(d - 1)],
        }
    }
}
fn count(n: &Node) -> i64 {
    let mut t = 1;
    for k in &n.kids {
        t += count(k);
    }
    t
}
fn main() {
    let mut t = 0;
    for _ in 0..4 {
        t += count(&build(18));
    }
    println!("{}", t);
}
