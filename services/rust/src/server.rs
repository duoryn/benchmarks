use axum::{Json, Router, extract::Query, response::IntoResponse, routing::get};
use serde::{Deserialize, Serialize};

#[derive(Deserialize)]
struct Params {
    q: Option<String>,
}

#[derive(Serialize)]
struct Answer {
    service: &'static str,
    q: String,
    hits: usize,
    index: &'static str,
}

async fn search(Query(params): Query<Params>) -> impl IntoResponse {
    let q = params.q.unwrap_or_default();
    let hits = q.chars().count();
    ([("x-service", "search")], Json(Answer { service: "search", q, hits, index: "main" }))
}

async fn serve(port: String) {
    let listener = tokio::net::TcpListener::bind(format!("127.0.0.1:{port}")).await.unwrap();
    axum::serve(listener, Router::new().route("/search", get(search))).await.unwrap();
}

fn main() {
    let mut args = std::env::args().skip(1);
    let (port, workers) = (args.next().unwrap(), args.next().unwrap().parse().unwrap());
    tokio::runtime::Builder::new_multi_thread().worker_threads(workers).enable_io().build().unwrap().block_on(serve(port));
}
