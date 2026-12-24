fn main() {
    let n: usize = std::env::args().nth(1).unwrap().parse().unwrap();
    let data = vec![65_u8; n];
    let prefix: [u8; 16] = data[..16].try_into().unwrap();
    let mut sum = 0_i64;
    for pos in (0..n).step_by(4096) { sum += data[pos] as i64; }
    drop(data);
    println!("{}", sum + prefix[15] as i64);
}
