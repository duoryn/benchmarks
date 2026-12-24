const std = @import("std");

pub fn main(init: std.process.Init) !void {
    var buffer: [64]u8 = undefined;
    var out: std.Io.File.Writer = .init(.stdout(), init.io, &buffer);
    const n = 10;
    var first: [n]usize = undefined;
    for (&first, 0..) |*slot, i| slot.* = i;
    var count: [n]usize = undefined;
    var perm: [n]usize = undefined;
    var most: i64 = 0;
    var sum: i64 = 0;
    var r: usize = n;
    var number: usize = 0;
    while (true) : (number += 1) {
        while (r != 1) : (r -= 1) count[r - 1] = r;
        perm = first;
        var flips: i64 = 0;
        while (perm[0] != 0) : (flips += 1) std.mem.reverse(usize, perm[0 .. perm[0] + 1]);
        most = @max(most, flips);
        sum += if (number % 2 == 0) flips else -flips;
        while (true) : (r += 1) {
            if (r == n) {
                try out.interface.print("{d}\n{d}\n", .{ sum, most });
                return out.interface.flush();
            }
            std.mem.rotate(usize, first[0 .. r + 1], 1);
            count[r] -= 1;
            if (count[r] > 0) break;
        }
    }
}
