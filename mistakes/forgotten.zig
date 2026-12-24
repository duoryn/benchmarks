const std = @import("std");

pub fn main() void {
    const total = 10 * 3;
    const reduced = total - 5;
    std.debug.print("{d}\n", .{total});
}
