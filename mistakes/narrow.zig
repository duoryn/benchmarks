const std = @import("std");

pub fn main(init: std.process.Init) !void {
    const args = try init.minimal.args.toSlice(init.arena.allocator());
    const data = try init.gpa.alloc(u8, 1);
    defer init.gpa.free(data);
    data[0] = @intCast(try std.fmt.parseInt(i64, args[1], 10));
    std.debug.print("{d}\n", .{data[0]});
}
