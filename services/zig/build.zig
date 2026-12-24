const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    const httpz = b.dependency("httpz", .{ .target = target, .optimize = optimize });
    const check = b.step("check", "Look for errors in the server");
    inline for (.{ "server", "work", "check" }) |name| {
        const program = b.addExecutable(.{
            .name = name,
            .root_module = b.createModule(.{
                .root_source_file = b.path(if (std.mem.eql(u8, name, "work")) "src/work.zig" else "src/server.zig"),
                .target = target,
                .optimize = optimize,
                .imports = &.{.{ .name = "httpz", .module = httpz.module("httpz") }},
            }),
        });
        if (std.mem.eql(u8, name, "check")) {
            check.dependOn(&program.step);
        } else {
            b.step(name, "Build this program").dependOn(&b.addInstallArtifact(program, .{}).step);
        }
    }
}
