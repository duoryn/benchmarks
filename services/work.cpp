#include <algorithm>
#include <chrono>
#include <cstdint>
#include <format>
#include <glaze/glaze.hpp>
#include <openssl/evp.h>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include <zlib.h>

using Clock = std::chrono::steady_clock;

struct User {
    int64_t id;
    std::string name, mail;
    std::vector<std::string> tags;
};

static int64_t next(int64_t seed) { return (seed * 1103515245 + 12345) % 2147483648; }

static std::vector<User> users(int64_t count) {
    int64_t seed = 42;
    std::vector<User> all;
    for (int64_t i = 0; i < count; i++) {
        seed = next(seed);
        all.push_back({i, std::format("User {}", seed), std::format("user{}@example.com", i), {"red", "green", "blue"}});
    }
    return all;
}

static std::string words(int count) {
    int64_t seed = 7;
    std::string text;
    for (int i = 0; i < count; i++) {
        seed = next(seed);
        text += std::format("w{} ", seed / 65536 % 5000);
    }
    return text;
}

static std::string gzip(const std::string &data) {
    z_stream stream{};
    if (deflateInit2(&stream, Z_DEFAULT_COMPRESSION, Z_DEFLATED, 15 + 16, 8, Z_DEFAULT_STRATEGY) != Z_OK) std::abort();
    std::string out(deflateBound(&stream, data.size()), '\0');
    stream.next_in = reinterpret_cast<Bytef *>(const_cast<char *>(data.data()));
    stream.avail_in = data.size();
    stream.next_out = reinterpret_cast<Bytef *>(out.data());
    stream.avail_out = out.size();
    if (deflate(&stream, Z_FINISH) != Z_STREAM_END) std::abort();
    out.resize(stream.total_out);
    deflateEnd(&stream);
    return out;
}

static void show(const char *name, Clock::time_point start, int64_t check) {
    auto time = std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start);
    std::println("{} {} {}", name, time.count(), check);
}

int main() {
    const auto people = users(10000);
    const std::string doc = glz::write_json(people).value(), text = words(200000), block(1048576, 'a');
    for (int round = 0; round < 5; round++) {
        auto start = Clock::now();
        show("write-json", start, glz::write_json(people).value().size());

        start = Clock::now();
        const auto read = glz::read_json<std::vector<User>>(doc).value();
        int64_t sum = 0;
        for (const User &user : read) sum += user.mail.size();
        show("read-json", start, sum);

        start = Clock::now();
        std::unordered_map<std::string_view, int64_t> seen;
        for (auto word : std::views::split(text, ' ')) seen[std::string_view(word)]++;
        show("count-words", start, seen["w42"]);

        std::vector<int64_t> numbers;
        int64_t seed = 42;
        for (int i = 0; i < 200000; i++) numbers.push_back(seed = next(seed));
        start = Clock::now();
        std::ranges::sort(numbers);
        show("sort-numbers", start, numbers[1000]);

        auto list = users(10000);
        start = Clock::now();
        std::ranges::stable_sort(list, {}, &User::name);
        show("sort-records", start, list[1000].id);

        start = Clock::now();
        unsigned char hash[32];
        EVP_Digest(block.data(), block.size(), hash, nullptr, EVP_sha256(), nullptr);
        show("sha256", start, hash[0]);

        start = Clock::now();
        show("gzip", start, gzip(doc).size());
    }
}
