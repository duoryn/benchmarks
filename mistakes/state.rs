enum State {
    Open,
    Paid,
    Sent,
}

fn label(state: State) -> &'static str {
    match state {
        State::Open => "open",
        State::Paid => "paid",
    }
}

fn main() {
    println!("{}", label(State::Sent));
}
