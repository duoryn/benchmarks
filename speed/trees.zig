const std = @import("std");
const Allocator = std.mem.Allocator;

const Node = struct {
    left: ?*Node = null,
    right: ?*Node = null,

    fn build(gpa: Allocator, depth: i64) Allocator.Error!*Node {
        const node = try gpa.create(Node);
        node.* = .{};
        if (depth > 0) {
            node.left = try build(gpa, depth - 1);
            node.right = try build(gpa, depth - 1);
        }
        return node;
    }

    fn count(node: *const Node) i64 {
        return if (node.left) |left| 1 + left.count() + node.right.?.count() else 1;
    }

    fn drop(node: *Node, gpa: Allocator) void {
        if (node.left) |left| {
            left.drop(gpa);
            node.right.?.drop(gpa);
        }
        gpa.destroy(node);
    }
};

pub fn main(init: std.process.Init) !void {
    var buffer: [64]u8 = undefined;
    var out: std.Io.File.Writer = .init(.stdout(), init.io, &buffer);
    var total: i64 = 0;
    for (0..4) |_| {
        const tree = try Node.build(init.gpa, 18);
        defer tree.drop(init.gpa);
        total += tree.count();
    }
    try out.interface.print("{d}\n", .{total});
    try out.interface.flush();
}
