const std = @import("std");
const httpz = @import("httpz");

fn search(request: *httpz.Request, response: *httpz.Response) !void {
    const query = try request.query();
    const q = query.get("q") orelse "";
    response.header("x-service", "search");
    try response.json(.{ .service = "search", .q = q, .hits = try std.unicode.utf8CountCodepoints(q), .index = "main" }, .{});
}

pub fn main(init: std.process.Init) !void {
    const args = try init.minimal.args.toSlice(init.arena.allocator());
    const threads = try std.fmt.parseInt(u16, args[2], 10);
    var server = try httpz.Server(void).init(init.io, init.gpa, .{
        .address = .localhost(try std.fmt.parseInt(u16, args[1], 10)),
        .workers = .{ .count = threads },
        .thread_pool = .{ .count = threads },
    }, {});
    defer server.deinit();
    var router = try server.router(.{});
    router.get("/search", search, .{});
    try server.listen();
}
