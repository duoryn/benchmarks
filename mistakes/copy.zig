const std = @import("std");

pub fn main(init: std.process.Init) !void {
    var prices: std.ArrayList(i64) = .empty;
    defer prices.deinit(init.gpa);
    try prices.appendSlice(init.gpa, &.{ 10, 20, 30 });
    const reduced = prices;
    reduced.items[0] = 5;
    std.debug.print("{d}\n", .{prices.items[0]});
}
