const std = @import("std");

fn depth(n: i64) i64 {
    var next = n + 1;
    std.mem.doNotOptimizeAway(&next);
    return depth(next) + 1;
}

pub fn main() void {
    std.debug.print("{d}\n", .{depth(0)});
}
