const std = @import("std");

const User = struct { name: []const u8 };

pub fn main(init: std.process.Init) !void {
    const args = try init.minimal.args.toSlice(init.arena.allocator());
    var users: std.StringHashMapUnmanaged(User) = .empty;
    defer users.deinit(init.gpa);
    try users.put(init.gpa, "1", .{ .name = "Ada" });
    std.debug.print("{s}\n", .{users.get(args[1]).name});
}
