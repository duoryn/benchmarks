const std = @import("std");
const Allocator = std.mem.Allocator;
const Sha256 = std.crypto.hash.sha2.Sha256;
const flate = std.compress.flate;

const User = struct { id: i64, name: []const u8, mail: []const u8, tags: []const []const u8 };

fn next(seed: i64) i64 {
    return @rem(seed * 1103515245 + 12345, 2147483648);
}

fn users(arena: Allocator, count: usize) ![]User {
    var seed: i64 = 42;
    const all = try arena.alloc(User, count);
    for (all, 0..) |*user, i| {
        seed = next(seed);
        user.* = .{
            .id = @intCast(i),
            .name = try std.fmt.allocPrint(arena, "User {d}", .{seed}),
            .mail = try std.fmt.allocPrint(arena, "user{d}@example.com", .{i}),
            .tags = &.{ "red", "green", "blue" },
        };
    }
    return all;
}

fn words(arena: Allocator, count: usize) ![]const u8 {
    var seed: i64 = 7;
    var text: std.ArrayList(u8) = .empty;
    for (0..count) |_| {
        seed = next(seed);
        try text.print(arena, "w{d} ", .{@rem(@divTrunc(seed, 65536), 5000)});
    }
    return text.items;
}

fn gzip(gpa: Allocator, data: []const u8) ![]u8 {
    var out: std.Io.Writer.Allocating = try .initCapacity(gpa, 4096);
    defer out.deinit();
    const window = try gpa.alloc(u8, flate.max_window_len);
    defer gpa.free(window);
    var stream: flate.Compress = try .init(&out.writer, window, .gzip, .default);
    try stream.writer.writeAll(data);
    try stream.finish();
    return out.toOwnedSlice();
}

fn byName(_: void, a: User, b: User) bool {
    return std.mem.lessThan(u8, a.name, b.name);
}

pub fn main(init: std.process.Init) !void {
    const gpa = init.gpa;
    const io = init.io;
    var buffer: [256]u8 = undefined;
    var out: std.Io.File.Writer = .init(.stdout(), io, &buffer);

    const arena = init.arena.allocator();
    const people = try users(arena, 10000);
    const doc = try std.json.Stringify.valueAlloc(arena, people, .{});
    const text = try words(arena, 200000);
    const block = try arena.alloc(u8, 1048576);
    @memset(block, 'a');

    var show: struct {
        io: std.Io,
        out: *std.Io.Writer,
        since: std.Io.Timestamp = undefined,

        fn start(self: *@This()) void {
            self.since = .now(self.io, .awake);
        }

        fn done(self: *@This(), name: []const u8, check: i64) !void {
            const time = self.since.durationTo(.now(self.io, .awake));
            try self.out.print("{s} {d} {d}\n", .{ name, time.toMicroseconds(), check });
        }
    } = .{ .io = io, .out = &out.interface };

    for (0..5) |_| {
        show.start();
        const written = try std.json.Stringify.valueAlloc(gpa, people, .{});
        try show.done("write-json", @intCast(written.len));
        gpa.free(written);

        show.start();
        const read = try std.json.parseFromSlice([]User, gpa, doc, .{});
        var sum: usize = 0;
        for (read.value) |user| sum += user.mail.len;
        try show.done("read-json", @intCast(sum));
        read.deinit();

        show.start();
        var seen: std.StringHashMapUnmanaged(i64) = .empty;
        var parts = std.mem.splitScalar(u8, text, ' ');
        while (parts.next()) |word| {
            const entry = try seen.getOrPutValue(gpa, word, 0);
            entry.value_ptr.* += 1;
        }
        try show.done("count-words", seen.get("w42").?);
        seen.deinit(gpa);

        const numbers = try gpa.alloc(i64, 200000);
        defer gpa.free(numbers);
        var seed: i64 = 42;
        for (numbers) |*number| {
            seed = next(seed);
            number.* = seed;
        }
        show.start();
        std.mem.sortUnstable(i64, numbers, {}, std.sort.asc(i64));
        try show.done("sort-numbers", numbers[1000]);

        const list = try gpa.dupe(User, people);
        defer gpa.free(list);
        show.start();
        std.mem.sort(User, list, {}, byName);
        try show.done("sort-records", list[1000].id);

        show.start();
        var hash: [Sha256.digest_length]u8 = undefined;
        Sha256.hash(block, &hash, .{});
        try show.done("sha256", hash[0]);

        show.start();
        const packed_doc = try gzip(gpa, doc);
        try show.done("gzip", @intCast(packed_doc.len));
        gpa.free(packed_doc);
    }
    try out.interface.flush();
}
