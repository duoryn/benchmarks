const std = @import("std");

pub fn main(init: std.process.Init) !void {
    const args = try init.minimal.args.toSlice(init.arena.allocator());
    const name = args[1];
    if (std.mem.eql(u8, name, "-")) {
        const name = "guest";
        std.debug.print("new {s}\n", .{name});
    }
    std.debug.print("Hello {s}\n", .{name});
}
