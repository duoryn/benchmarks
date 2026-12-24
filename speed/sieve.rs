fn main() {
    let n: usize = 20000000;
    let mut m = vec![1u8; n + 1];
    let mut i = 2;
    while i * i <= n {
        if m[i] == 1 {
            let mut j = i * i;
            while j <= n {
                m[j] = 0;
                j += i;
            }
        }
        i += 1;
    }
    let mut c: i64 = 0;
    for k in 2..=n {
        c += m[k] as i64;
    }
    println!("{}", c);
}
