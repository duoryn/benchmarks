const std = @import("std");

pub fn main(init: std.process.Init) !void {
    var buffer: [64]u8 = undefined;
    var out: std.Io.File.Writer = .init(.stdout(), init.io, &buffer);
    const n = 20000000;
    const marks = try init.gpa.alloc(u8, n + 1);
    defer init.gpa.free(marks);
    @memset(marks, 1);
    var i: usize = 2;
    while (i * i <= n) : (i += 1) {
        if (marks[i] == 1) {
            var j = i * i;
            while (j <= n) : (j += i) marks[j] = 0;
        }
    }
    var count: i64 = 0;
    for (marks[2..]) |mark| count += mark;
    try out.interface.print("{d}\n", .{count});
    try out.interface.flush();
}
