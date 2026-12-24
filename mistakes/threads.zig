const std = @import("std");

fn count(total: *volatile i64) void {
    for (0..10000000) |_| total.* += 1;
}

pub fn main() !void {
    var total: i64 = 0;
    const first = try std.Thread.spawn(.{}, count, .{&total});
    const second = try std.Thread.spawn(.{}, count, .{&total});
    first.join();
    second.join();
    std.debug.print("{d}\n", .{total});
}
