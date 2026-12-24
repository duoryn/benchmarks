#include <drogon/drogon.h>
#include <glaze/glaze.hpp>

struct Answer {
    std::string_view service, q;
    size_t hits;
    std::string_view index;
};

int main(int, char **args) {
    drogon::app()
        .registerHandler("/search",
                         [](const drogon::HttpRequestPtr &request, std::function<void(const drogon::HttpResponsePtr &)> &&send) {
                             const std::string &q = request->getParameter("q");
                             size_t hits = std::ranges::count_if(q, [](char c) { return (c & 0xc0) != 0x80; });
                             auto response = drogon::HttpResponse::newHttpResponse(drogon::k200OK, drogon::CT_APPLICATION_JSON);
                             response->addHeader("x-service", "search");
                             response->setBody(glz::write_json(Answer{"search", q, hits, "main"}).value());
                             send(response);
                         },
                         {drogon::Get})
        .addListener("127.0.0.1", std::atoi(args[1]))
        .setThreadNum(std::atoi(args[2]))
        .run();
}
