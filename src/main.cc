#include <drogon/drogon.h>
using namespace drogon;

int main() {
    app().addListener("0.0.0.0", 8080);

    app().registerHandler("/", [](const HttpRequestPtr &, std::function<void(const HttpResponsePtr &)> &&callback) {
        auto resp = HttpResponse::newFileResponse("public/index.html");
        resp->setContentTypeCode(CT_TEXT_HTML);
        callback(resp);
    });

    app().registerHandler("/api/hello", [](const HttpRequestPtr &, std::function<void(const HttpResponsePtr &)> &&callback) {
        Json::Value json;
        json["message"] = "";
        json["time"] = (Json::Int64)time(nullptr);
        callback(HttpResponse::newHttpJsonResponse(json));
    });

    app().run();
}
