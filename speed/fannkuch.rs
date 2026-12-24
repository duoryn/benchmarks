fn main() {
    let n = std::hint::black_box(10);
    let mut first: Vec<usize> = (0..n).collect();
    let mut count = vec![0; n];
    let mut perm = first.clone();
    let (mut most, mut sum, mut r) = (0, 0, n);
    for number in 0.. {
        while r != 1 {
            count[r - 1] = r;
            r -= 1;
        }
        perm.copy_from_slice(&first);
        let mut flips = 0;
        while perm[0] != 0 {
            let k = perm[0];
            perm[..=k].reverse();
            flips += 1;
        }
        most = most.max(flips);
        sum += if number % 2 == 0 { flips } else { -flips };
        loop {
            if r == n {
                println!("{sum}\n{most}");
                return;
            }
            first[..=r].rotate_left(1);
            count[r] -= 1;
            if count[r] > 0 {
                break;
            }
            r += 1;
        }
    }
}
