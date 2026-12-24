const std = @import("std");

pub fn main(init: std.process.Init) !void {
    const args = try init.minimal.args.toSlice(init.arena.allocator());
    var retries: i64 = 3;
    if (std.mem.eql(u8, args[1], "off")) retries == 0;
    std.debug.print("{d}\n", .{retries});
}
