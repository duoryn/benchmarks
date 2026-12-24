const std = @import("std");

const N = 2000;

fn part(i: usize, j: usize) f64 {
    return 1.0 / @as(f64, @floatFromInt((i + j) * (i + j + 1) / 2 + i + 1));
}

fn times(v: []const f64, result: []f64) void {
    for (result, 0..) |*slot, i| {
        var sum: f64 = 0;
        for (v, 0..) |x, j| sum += part(i, j) * x;
        slot.* = sum;
    }
}

fn timesTurned(v: []const f64, result: []f64) void {
    for (result, 0..) |*slot, i| {
        var sum: f64 = 0;
        for (v, 0..) |x, j| sum += part(j, i) * x;
        slot.* = sum;
    }
}

pub fn main(init: std.process.Init) !void {
    var buffer: [64]u8 = undefined;
    var out: std.Io.File.Writer = .init(.stdout(), init.io, &buffer);
    const arena = init.arena.allocator();
    const u = try arena.alloc(f64, N);
    const v = try arena.alloc(f64, N);
    const t = try arena.alloc(f64, N);
    @memset(u, 1);
    for (0..10) |_| {
        times(u, t);
        timesTurned(t, v);
        times(v, t);
        timesTurned(t, u);
    }
    var uv: f64 = 0;
    var vv: f64 = 0;
    for (u, v) |a, b| {
        uv += a * b;
        vv += b * b;
    }
    try out.interface.print("{d:.9}\n", .{@sqrt(uv / vv)});
    try out.interface.flush();
}
