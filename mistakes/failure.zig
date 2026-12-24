const std = @import("std");

pub fn main(init: std.process.Init) void {
    std.Io.Dir.renameAbsolute("/missing/new", "/missing/live", init.io);
    std.debug.print("published\n", .{});
}
