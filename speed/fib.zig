const std = @import("std");

fn fib(n: i64) i64 {
    return if (n < 2) n else fib(n - 1) + fib(n - 2);
}

pub fn main(init: std.process.Init) !void {
    var buffer: [64]u8 = undefined;
    var out: std.Io.File.Writer = .init(.stdout(), init.io, &buffer);
    var n: i64 = 38;
    std.mem.doNotOptimizeAway(&n);
    try out.interface.print("{d}\n", .{fib(n)});
    try out.interface.flush();
}
