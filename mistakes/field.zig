const std = @import("std");

const Order = struct { id: i64, price: i64 };

pub fn main() void {
    const order: Order = .{ .id = 7 };
    std.debug.print("{d}\n", .{order.price});
}
