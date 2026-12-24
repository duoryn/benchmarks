const std = @import("std");

fn greeting(buffer: []u8, name: []const u8) ![]const u8 {
    const io = std.Io.Threaded.global_single_threaded.io();
    var secret: [64]u8 = undefined;
    const found = try std.Io.Dir.cwd().readFile(io, "/etc/hostname", &secret);
    return std.fmt.bufPrint(buffer, "Hello {s} {d}", .{ name, found.len });
}

pub fn main() !void {
    var buffer: [64]u8 = undefined;
    std.debug.print("{s}\n", .{try greeting(&buffer, "Ada")});
}
