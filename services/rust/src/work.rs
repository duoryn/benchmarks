use serde::{Deserialize, Serialize};
use sha2::{Digest, Sha256};
use std::{collections::HashMap, io::Write, time::Instant};

#[derive(Serialize, Deserialize)]
struct User {
    id: i64,
    name: String,
    mail: String,
    tags: Vec<String>,
}

fn next(seed: i64) -> i64 {
    (seed * 1103515245 + 12345) % 2147483648
}

fn users(count: i64) -> Vec<User> {
    let mut seed = 42;
    (0..count)
        .map(|id| {
            seed = next(seed);
            User { id, name: format!("User {seed}"), mail: format!("user{id}@example.com"), tags: ["red", "green", "blue"].map(String::from).to_vec() }
        })
        .collect()
}

fn words(count: i64) -> String {
    let mut seed = 7;
    let mut text = String::new();
    for _ in 0..count {
        seed = next(seed);
        text += &format!("w{} ", seed / 65536 % 5000);
    }
    text
}

fn show(name: &str, start: Instant, check: i64) {
    println!("{name} {} {check}", start.elapsed().as_micros());
}

fn main() {
    let people = users(10000);
    let doc = serde_json::to_string(&people).unwrap();
    let text = words(200000);
    let block = vec![97u8; 1048576];
    for _ in 0..5 {
        let start = Instant::now();
        show("write-json", start, serde_json::to_string(&people).unwrap().len() as i64);

        let start = Instant::now();
        let read: Vec<User> = serde_json::from_str(&doc).unwrap();
        show("read-json", start, read.iter().map(|u| u.mail.len() as i64).sum());

        let start = Instant::now();
        let mut seen: HashMap<&str, i64> = HashMap::new();
        for word in text.split(' ') {
            *seen.entry(word).or_insert(0) += 1;
        }
        show("count-words", start, seen["w42"]);

        let mut seed = 42;
        let mut numbers = Vec::new();
        for _ in 0..200000 {
            seed = next(seed);
            numbers.push(seed);
        }
        let start = Instant::now();
        numbers.sort_unstable();
        show("sort-numbers", start, numbers[1000]);

        let mut list = users(10000);
        let start = Instant::now();
        list.sort_by(|a, b| a.name.cmp(&b.name));
        show("sort-records", start, list[1000].id);

        let start = Instant::now();
        let hash = Sha256::digest(&block);
        show("sha256", start, hash[0] as i64);

        let start = Instant::now();
        let mut writer = flate2::write::GzEncoder::new(Vec::new(), flate2::Compression::default());
        writer.write_all(doc.as_bytes()).unwrap();
        show("gzip", start, writer.finish().unwrap().len() as i64);
    }
}
