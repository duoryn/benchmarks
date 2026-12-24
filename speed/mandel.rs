fn main() {
    let mut inside = 0i64;
    let mut cy = -1.5f64;
    for _ in 0..600 {
        let mut cx = -2.0f64;
        for _ in 0..600 {
            let (mut zr, mut zi, mut k) = (0.0f64, 0.0f64, 0i64);
            while k < 200 && zr * zr + zi * zi <= 4.0 {
                let t = zr * zr - zi * zi + cx;
                zi = 2.0 * zr * zi + cy;
                zr = t;
                k += 1;
            }
            if k == 200 {
                inside += 1;
            }
            cx += 0.005;
        }
        cy += 0.005;
    }
    println!("{}", inside);
}
