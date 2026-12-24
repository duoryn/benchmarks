const std = @import("std");

pub fn main(init: std.process.Init) !void {
    var args = init.minimal.args.iterate();
    _ = args.skip();
    const size = try std.fmt.parseInt(usize, args.next() orelse return error.MissingInput, 10);
    if (size < 16 or args.next() != null) return error.InvalidInput;

    const allocator = std.heap.page_allocator;
    var prefix: [16]u8 = undefined;
    var sum: i64 = 0;
    {
        const data = try allocator.alloc(u8, size);
        defer allocator.free(data);
        @memset(data, 65);
        prefix = data[0..16].*;
        var pos: usize = 0;
        while (pos < size) : (pos += 4096)
            sum += data[pos];
    }

    var buffer: [64]u8 = undefined;
    var out: std.Io.File.Writer = .init(.stdout(), init.io, &buffer);
    try out.interface.print("{d}\n", .{sum + prefix[15]});
    try out.interface.flush();
}
