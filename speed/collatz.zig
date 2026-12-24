const std = @import("std");

pub fn main(init: std.process.Init) !void {
    var buffer: [64]u8 = undefined;
    var out: std.Io.File.Writer = .init(.stdout(), init.io, &buffer);
    var best: i64 = 0;
    var at: i64 = 0;
    var s: i64 = 1;
    while (s < 1000000) : (s += 1) {
        var n = s;
        var steps: i64 = 0;
        while (n != 1) : (steps += 1) {
            n = if (@rem(n, 2) == 0) @divTrunc(n, 2) else 3 * n + 1;
        }
        if (steps > best) {
            best = steps;
            at = s;
        }
    }
    try out.interface.print("{d}\n", .{at});
    try out.interface.flush();
}
