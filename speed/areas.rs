use std::collections::{BinaryHeap, HashMap};
use std::cmp::Reverse;
use std::fmt::Write;
use std::hint::black_box;
use std::time::Instant;

#[derive(Clone, Copy)]
struct Vec3 { x: f64, y: f64, z: f64 }
struct Body { x: f64, y: f64, vx: f64, vy: f64, hits: i64 }
#[derive(Clone)]
struct Sale { id: i64, shop: i64, cents: i64, name: String }
enum Token { Number(i64), Sign(u8), End }
enum Tree { Leaf(i64), Pair(Box<Tree>, Box<Tree>) }

fn next(seed: i64) -> i64 { (seed * 1103515245 + 12345) % 2147483648 }

fn tak(x: i64, y: i64, z: i64) -> i64 {
    if y >= x { return z; }
    tak(tak(x - 1, y, z), tak(y - 1, z, x), tak(z - 1, x, y))
}
fn calls() -> i64 { tak(black_box(24), 16, 8) }

fn matrix() -> i64 {
    let n = black_box(160usize);
    let mut a: Vec<Vec<f64>> = Vec::new();
    let mut b: Vec<Vec<f64>> = Vec::new();
    for i in 0..n {
        let mut row = Vec::new();
        let mut other = Vec::new();
        for j in 0..n {
            row.push((i * j % 7) as f64 + 0.5);
            other.push(((i + j) % 5) as f64 - 1.5);
        }
        a.push(row);
        b.push(other);
    }
    let mut c = vec![vec![0.0; n]; n];
    for i in 0..n {
        for j in 0..n {
            let mut sum = 0.0;
            for k in 0..n { sum += a[i][k] * b[k][j]; }
            c[i][j] = sum;
        }
    }
    let mut trace = 0.0;
    for i in 0..n { trace += c[i][n - 1 - i]; }
    trace as i64
}

fn particles() -> i64 {
    let mut all: Vec<Body> = Vec::new();
    for i in 0..black_box(1000) { all.push(Body { x: (i % 100) as f64, y: (i % 37) as f64, vx: (i % 11) as f64 - 5.0, vy: (i % 13) as f64 - 6.0, hits: 0 }); }
    for _ in 0..500 {
        for b in all.iter_mut() {
            b.x += b.vx * 0.01;
            b.y += b.vy * 0.01;
            if b.x < 0.0 || b.x > 100.0 { b.vx = -b.vx; b.hits += 1; }
            if b.y < 0.0 || b.y > 100.0 { b.vy = -b.vy; b.hits += 1; }
        }
    }
    all.iter().map(|b| b.hits).sum()
}

fn plus(a: Vec3, b: Vec3) -> Vec3 { Vec3 { x: a.x + b.x, y: a.y + b.y, z: a.z + b.z } }
fn times(a: Vec3, k: f64) -> Vec3 { Vec3 { x: a.x * k, y: a.y * k, z: a.z * k } }
fn dot(a: Vec3, b: Vec3) -> f64 { a.x * b.x + a.y * b.y + a.z * b.z }

fn vectors() -> i64 {
    let mut place = Vec3 { x: black_box(1.0), y: 0.0, z: 0.5 };
    let mut speed = Vec3 { x: 0.0, y: 1.0, z: 0.1 };
    let mut sum = 0.0;
    for _ in 0..500000 {
        let pull = times(place, -1.0 / (0.1 + dot(place, place)));
        speed = plus(speed, times(pull, 0.001));
        place = plus(place, times(speed, 0.001));
        sum += dot(speed, place);
    }
    (sum * 1000.0) as i64
}

fn grow() -> i64 {
    let mut items = Vec::new();
    for i in 0..black_box(2000000i64) { items.push(i % 1000); }
    let mut sum = 0;
    for x in &black_box(items) { sum += x; }
    sum
}

fn middle() -> i64 {
    let mut items = Vec::new();
    for i in 0..black_box(5000i64) { items.insert(items.len() / 2, i); }
    let mut sum = 0;
    while !items.is_empty() {
        sum = (sum * 31 + items[items.len() / 2]) % 1000003;
        items.remove(items.len() / 2);
    }
    sum
}

fn life() -> i64 {
    let n = black_box(128usize);
    let mut grid: Vec<Vec<i64>> = Vec::new();
    let mut seed = 5;
    for _ in 0..n {
        let mut row = Vec::new();
        for _ in 0..n {
            seed = next(seed);
            row.push(if seed / 65536 % 3 == 0 { 1 } else { 0 });
        }
        grid.push(row);
    }
    for _ in 0..40 {
        let mut after = Vec::new();
        for i in 0..n {
            let mut row = Vec::new();
            for j in 0..n {
                let mut around = 0;
                for di in 0..3 {
                    for dj in 0..3 {
                        if di != 1 || dj != 1 { around += grid[(i + di + n - 1) % n][(j + dj + n - 1) % n]; }
                    }
                }
                row.push(if around == 3 || around == 2 && grid[i][j] == 1 { 1 } else { 0 });
            }
            after.push(row);
        }
        grid = after;
    }
    grid.iter().map(|row| row.iter().sum::<i64>()).sum()
}

fn int_map() -> i64 {
    let mut counts: HashMap<i64, i64> = HashMap::new();
    let mut seed = 1;
    for _ in 0..black_box(500000) {
        seed = next(seed);
        *counts.entry(seed / 65536 % 50000).or_insert(0) += 1;
    }
    let mut most = 0;
    for (key, count) in &counts { most = most.max(count * 100000 + key); }
    most + counts.len() as i64
}

fn words_text(count: i64) -> String {
    let mut seed = 7;
    let mut text = String::new();
    for _ in 0..count {
        seed = next(seed);
        write!(text, "w{} ", seed / 65536 % 5000).unwrap();
    }
    text
}

fn text_map() -> i64 {
    let text = words_text(200000);
    let mut seen: HashMap<&str, i64> = HashMap::new();
    for word in text.split(' ') { *seen.entry(word).or_insert(0) += 1; }
    seen["w42"] * 10000 + seen.len() as i64
}

fn building() -> i64 {
    let mut text = String::new();
    for i in 0..black_box(300000) {
        text += "k";
        write!(text, "{}", i).unwrap();
        text += if i % 2 == 0 { "," } else { ";" };
    }
    text.len() as i64
}

fn searching() -> i64 {
    let text = words_text(150000);
    let mut at = 0;
    let mut found = 0;
    while at < text.len() {
        match text[at..].find("w42 ") {
            Some(i) => { at += i; found += at % 7 + 1; at += 1; }
            None => at = text.len(),
        }
    }
    (found + if text.contains("w99999") { 1 } else { 0 }) as i64
}

fn table(rows: i64) -> String {
    let mut seed = 3;
    let mut out = String::new();
    for i in 0..rows {
        seed = next(seed);
        writeln!(out, "{},{},name{},{}", i, seed / 65536, seed % 100, seed % 977).unwrap();
    }
    out
}

fn read_table() -> i64 {
    let mut sum = 0;
    for line in table(50000).lines() {
        let parts: Vec<&str> = line.split(',').collect();
        sum += parts[1].parse::<i64>().unwrap_or(0) + parts[3].parse::<i64>().unwrap_or(0) + parts[2].len() as i64;
    }
    sum
}

fn replacing() -> i64 { table(50000).replace(",name", " | ").replace("\n", "\r\n").len() as i64 }

fn letters() -> i64 {
    let text = table(50000);
    if text.to_ascii_uppercase().to_ascii_lowercase() == text { text.to_ascii_uppercase().find("NAME7,").unwrap() as i64 } else { 0 }
}

fn numbers() -> i64 {
    let mut seed = 9;
    let mut sum = 0;
    for _ in 0..black_box(100000) {
        seed = next(seed);
        let x = seed as f64 / 1024.0 + 1.0;
        let text = x.to_string();
        sum += text.len() as i64;
        if text.parse::<f64>().unwrap_or(0.0) == x { sum += 1; }
    }
    sum
}

fn sort_texts() -> i64 {
    let mut seed = 11;
    let mut words = Vec::new();
    for _ in 0..black_box(100000) {
        seed = next(seed);
        words.push(format!("n{}", seed));
    }
    words.sort();
    words[0].len() as i64 + words[50000].len() as i64 * 100 + words[777][1..].parse::<i64>().unwrap()
}

fn sales(count: i64) -> Vec<Sale> {
    let mut seed = 13;
    let mut all = Vec::new();
    for i in 0..count {
        seed = next(seed);
        all.push(Sale { id: i, shop: seed / 65536 % 100, cents: seed % 10007, name: format!("sale{}", i % 50) });
    }
    all
}

fn sort_records() -> i64 {
    let mut sorted = sales(black_box(100000));
    sorted.sort_by_key(|s| s.cents);
    sorted[0].id + sorted[50000].id + sorted[99999].id
}

fn grouping() -> i64 {
    let mut totals: HashMap<String, i64> = HashMap::new();
    for s in sales(200000) { *totals.entry(s.name).or_insert(0) += s.cents; }
    let mut best = 0;
    let mut names: Vec<&String> = totals.keys().collect();
    names.sort();
    for name in names { best = (best * 7 + totals[name]) % 1000003; }
    best
}

fn pipeline() -> i64 {
    let all = sales(100000);
    let mut sum = 0;
    for shop in 0..20 {
        sum += all.iter().filter(|s| s.shop == shop).map(|s| s.cents * 2).sum::<i64>() + all.iter().filter(|s| s.cents > 5000 + shop).count() as i64;
    }
    sum
}

fn tokens(text: &str) -> Vec<Token> {
    let data = text.as_bytes();
    let mut out = Vec::new();
    let mut i = 0;
    while i < data.len() {
        let c = data[i];
        if c.is_ascii_digit() {
            let mut value = 0;
            while i < data.len() && data[i].is_ascii_digit() {
                value = value * 10 + (data[i] - 48) as i64;
                i += 1;
            }
            out.push(Token::Number(value));
        } else {
            if c != 32 { out.push(Token::Sign(c)); }
            i += 1;
        }
    }
    out.push(Token::End);
    out
}

fn calculate() -> i64 {
    let mut text = String::from("1");
    let mut seed = 17;
    for _ in 0..black_box(100000) {
        seed = next(seed);
        text += if seed / 65536 % 3 == 0 { " * " } else if seed / 65536 % 3 == 1 { " + " } else { " - " };
        write!(text, "{}", seed / 1024 % 100).unwrap();
    }
    let mut sum = 0;
    let mut product = 0;
    let mut sign = 1;
    let mut multiply = false;
    for token in tokens(&text) {
        match token {
            Token::Number(value) => product = if multiply { product * value % 1000003 } else { sign * value },
            Token::Sign(code) => {
                multiply = code == 42;
                if code != 42 {
                    sum += product;
                    sign = if code == 45 { -1 } else { 1 };
                }
            }
            Token::End => sum += product,
        }
    }
    sum
}

fn grown(depth: i64, value: i64) -> Tree {
    if depth == 0 { return Tree::Leaf(value); }
    Tree::Pair(Box::new(grown(depth - 1, value * 2)), Box::new(grown(depth - 1, value * 2 + 1)))
}
fn added(t: &Tree) -> i64 {
    match t {
        Tree::Leaf(value) => *value,
        Tree::Pair(left, right) => added(left) + added(right),
    }
}
fn trees() -> i64 {
    let mut sum = 0;
    for i in 0..black_box(10) { sum += added(&grown(15, i)); }
    sum
}

fn bytes_work() -> i64 {
    let mut data = vec![0u8; black_box(1000000)];
    for i in 0..data.len() { data[i] = ((i * 7 + i / 256) % 256) as u8; }
    let mut sum = 0i64;
    for &b in &data { if b >= 97 && b <= 122 { sum += 1 } else if b == 10 { sum += 3 } }
    for i in 0..data.len() { data[i] ^= 90; }
    for i in 0..data.len() { sum = (sum * 31 + data[i] as i64) % 1000003; }
    sum
}

fn paths() -> i64 {
    let n = black_box(200i64);
    let mut cost = Vec::new();
    let mut seed = 19;
    for _ in 0..n * n {
        seed = next(seed);
        cost.push(seed / 65536 % 9 + 1);
    }
    let mut best = vec![1000000000i64; (n * n) as usize];
    let mut heap = BinaryHeap::new();
    heap.push(Reverse((0i64, 0i64)));
    best[0] = 0;
    while let Some(Reverse((total, at))) = heap.pop() {
        if total == best[at as usize] {
            for way in 0..4 {
                let row = at / n + if way == 0 { 1 } else if way == 1 { -1 } else { 0 };
                let column = at % n + if way == 2 { 1 } else if way == 3 { -1 } else { 0 };
                if row >= 0 && row < n && column >= 0 && column < n {
                    let to = (row * n + column) as usize;
                    let sum = total + cost[to];
                    if sum < best[to] {
                        best[to] = sum;
                        heap.push(Reverse((sum, to as i64)));
                    }
                }
            }
        }
    }
    best[(n * n - 1) as usize]
}

fn finding() -> i64 {
    let mut names = Vec::new();
    for i in 0..black_box(1000) { names.push(format!("person number {}", i)); }
    let mut sum = 0;
    for i in 0..2000 {
        let name = format!("person number {}", i * 7 % 1100);
        sum += names.iter().position(|n| *n == name).unwrap_or(names.len());
    }
    sum as i64
}

fn characters() -> i64 {
    let text = "größer als 5 €, naïve façade — ".repeat(black_box(5000));
    let mut out: Vec<String> = Vec::new();
    for c in text.chars() { if c != ' ' { out.push(c.to_string()); } }
    out.reverse();
    out.join("").len() as i64
}

fn files() -> i64 {
    let path = "/dev/shm/areas-rust.txt";
    std::fs::write(path, table(100000)).unwrap();
    let mut sum = 0;
    for line in std::fs::read_to_string(path).unwrap().lines() { sum += line.len() as i64; }
    sum
}

fn first_above(items: &[i64], limit: i64) -> Option<i64> {
    for &x in items { if x > limit { return Some(x); } }
    None
}
fn options() -> i64 {
    let items = black_box(vec![3, 9, 27, 81, 243, 729]);
    let mut sum = 0;
    for i in 0..2000000 {
        match first_above(&items, i % 800) {
            Some(x) => sum += x,
            None => sum += 1,
        }
    }
    sum
}

fn walking() -> i64 {
    let mut ages: HashMap<String, i64> = HashMap::new();
    let mut order: Vec<String> = Vec::new();
    for i in 0..black_box(100000) {
        let name = format!("user{}", i * 17 % 100000);
        order.push(name.clone());
        ages.insert(name, i);
    }
    let mut sum = 0;
    for name in &order { sum = (sum * 3 + ages[name]) % 1000003; }
    for age in ages.values() { sum += age % 3; }
    sum
}

fn main() {
    let areas: [(&str, fn() -> i64); 28] = [("calls", calls), ("matrix", matrix), ("particles", particles), ("vectors", vectors), ("grow", grow), ("middle", middle), ("life", life), ("int-map", int_map), ("text-map", text_map), ("building", building), ("searching", searching), ("read-table", read_table), ("replacing", replacing), ("letters", letters), ("numbers", numbers), ("sort-texts", sort_texts), ("sort-records", sort_records), ("grouping", grouping), ("pipeline", pipeline), ("calculate", calculate), ("trees", trees), ("bytes", bytes_work), ("paths", paths), ("finding", finding), ("characters", characters), ("files", files), ("options", options), ("walking", walking)];
    let only: Vec<String> = std::env::args().skip(1).collect();
    for (name, work) in areas {
        if only.is_empty() || only[0] == name {
            let mut best = u128::MAX;
            let mut sum = 0;
            for _ in 0..5 {
                let start = Instant::now();
                sum = black_box(work());
                best = best.min(start.elapsed().as_nanos());
            }
            println!("{} {:.3} {}", name, best as f64 / 1e6, sum);
        }
    }
}
