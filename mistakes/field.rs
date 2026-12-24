struct Order {
    id: i64,
    price: i64,
}

fn main() {
    let order = Order { id: 7 };
    println!("{} {}", order.id, order.price);
}
