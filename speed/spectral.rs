const N: usize = 2000;

fn part(i: usize, j: usize) -> f64 {
    1.0 / ((i + j) * (i + j + 1) / 2 + i + 1) as f64
}

fn times(v: &[f64]) -> Vec<f64> {
    (0..N).map(|i| v.iter().enumerate().map(|(j, x)| part(i, j) * x).sum()).collect()
}

fn times_turned(v: &[f64]) -> Vec<f64> {
    (0..N).map(|i| v.iter().enumerate().map(|(j, x)| part(j, i) * x).sum()).collect()
}

fn main() {
    let mut u = vec![1.0; N];
    let mut v = vec![0.0; N];
    for _ in 0..10 {
        v = times_turned(&times(&u));
        u = times_turned(&times(&v));
    }
    let uv: f64 = u.iter().zip(&v).map(|(a, b)| a * b).sum();
    let vv: f64 = v.iter().map(|x| x * x).sum();
    println!("{:.9}", (uv / vv).sqrt());
}
