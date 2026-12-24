const std = @import("std");

const State = enum { open, paid, sent };

fn label(state: State) []const u8 {
    return switch (state) {
        .open => "open",
        .paid => "paid",
    };
}

pub fn main() void {
    std.debug.print("{s}\n", .{label(.sent)});
}
