fn main() {
    let (mut best, mut at) = (0i64, 0i64);
    for s in 1..1000000i64 {
        let (mut n, mut k) = (s, 0i64);
        while n != 1 {
            if n % 2 == 0 {
                n = n / 2
            } else {
                n = 3 * n + 1
            }
            k += 1;
        }
        if k > best {
            best = k;
            at = s;
        }
    }
    println!("{}", at);
}
