const std = @import("std");

pub fn main(init: std.process.Init) !void {
    const args = try init.minimal.args.toSlice(init.arena.allocator());
    const balance = try std.fmt.parseInt(i64, args[1], 10);
    std.debug.print("{d}\n", .{balance + 1});
}
