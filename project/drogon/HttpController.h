#pragma once

#include <string>
#include <memory>
#include <functional>
#include "json/json.h"

namespace drogon {

    // --- HTTP Method Enum ---
    enum HttpMethod { Get, Post, Put, Delete, Options, Head, Patch };
    
    // --- HTTP Status Codes ---
    enum HttpStatusCode {
        k200OK = 200,
        k201Created = 201,
        k400BadRequest = 400,
        k401Unauthorized = 401,
        k404NotFound = 404,
        k500InternalServerError = 500
    };

    // ---Request & Response Classes ---
    class HttpRequest {
    public:
        virtual ~HttpRequest() {}
        virtual std::string getHeader(const std::string& field) const = 0;
        virtual const Json::Value& getJsonObject() const = 0;
    };

    class HttpResponse {
    public:
        virtual ~HttpResponse() {}
        static std::shared_ptr<HttpResponse> newHttpResponse();
        static std::shared_ptr<HttpResponse> newHttpJsonResponse(const Json::Value& data);
        
        virtual void setStatusCode(HttpStatusCode code) = 0;
        virtual void setBody(const std::string& body) = 0;
    };
    
    using HttpRequestPtr = std::shared_ptr<HttpRequest>;
    using HttpResponsePtr = std::shared_ptr<HttpResponse>;
    using AdviceCallback = std::function<void(const HttpResponsePtr&)>;


    // --- Base Controller Class ---
    template <typename T>
    class HttpController {
    public:
        virtual ~HttpController() {}
    };

    // --- Macros for defining routes within a controller ---
    #define METHOD_LIST_BEGIN virtual void registerRoutes() {
    #define METHOD_LIST_END }
    #define ADD_METHOD_TO(className, handler, path, ...) \
        do { \
            \
            std::cout << "Registering route: " << #path << " to handler " << #handler << std::endl; \
        } while(0)


}