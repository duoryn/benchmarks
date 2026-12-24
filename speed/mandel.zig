const std = @import("std");

pub fn main(init: std.process.Init) !void {
    var buffer: [64]u8 = undefined;
    var out: std.Io.File.Writer = .init(.stdout(), init.io, &buffer);
    var inside: i64 = 0;
    var cy: f64 = -1.5;
    for (0..600) |_| {
        var cx: f64 = -2.0;
        for (0..600) |_| {
            var zr: f64 = 0;
            var zi: f64 = 0;
            var k: i64 = 0;
            while (k < 200 and zr * zr + zi * zi <= 4.0) : (k += 1) {
                const t = zr * zr - zi * zi + cx;
                zi = 2.0 * zr * zi + cy;
                zr = t;
            }
            if (k == 200) inside += 1;
            cx += 0.005;
        }
        cy += 0.005;
    }
    try out.interface.print("{d}\n", .{inside});
    try out.interface.flush();
}
