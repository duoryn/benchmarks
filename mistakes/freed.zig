const std = @import("std");

pub fn main(init: std.process.Init) !void {
    const args = try init.minimal.args.toSlice(init.arena.allocator());
    const name = try init.gpa.dupe(u8, args[1]);
    const kept = name;
    init.gpa.free(name);
    const other = try init.gpa.dupe(u8, args[2]);
    defer init.gpa.free(other);
    std.debug.print("{s}\n", .{kept});
}
