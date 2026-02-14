#include "crow.h"
#include "file_storage.hpp"
#include <iostream>

int main() {
    crow::SimpleApp app;
    FileStorage storage("./storage");

    CROW_ROUTE(app, "/health")
    ([](){
        return crow::response(200, "API is healthy!");
    });

    CROW_ROUTE(app, "/upload/<string>")
    .methods("POST"_method)
    ([&storage](const crow::request& req, std::string filename){
        if (storage.save_file(filename, req.body)){
            crow::json::wvalue response;
            response["message"] = "File uploaded successfully";
            response["filename"] = filename;
            response["size"] = req.body.size();
            return crow::response(201, response);
    }
    return crow::response(500, "failed to save file");
});

    CROW_ROUTE(app, "/download/<string>")
        ([&storage](std::string filename){
            auto content = storage.get_file(filename);
            if (content) {
                crow::response res(*content);
                res.add_header("Content-Disposition", 
                            "attachment; filename=\"" + filename + "\"");
                return res;
            }
            return crow::response(404, "File not found");
});

CROW_ROUTE(app, "/delete/<string>")
.methods("DELETE"_method)
([&storage](std::string filename){
    if(storage.delete_file(filename)){
        crow::json::wvalue response;
        response["message"] = "File deleted successfully";
        response["filename"] = filename;
        return crow::response(200,response);
    }
    return crow::response(404, "file not found");
});

CROW_ROUTE(app, "/files")
([&storage](){
    auto files = storage.list_files();
    crow::json::wvalue response;
    response["files"] = files;
    response["count"] = files.size();
    return crow::response(200, response);
});

std::cout << "file storage api running on http://localhost:8080" <<std::endl;
std::cout << "endpoints:" <<std::endl;
std::cout << " GET /health - health check" << std::endl;
std::cout << " POST /upload/<filename> - Upload file" << std::endl;
std::cout << " GET /download/<filename> - Download file" << std::endl;
std::cout << " DELETE /delete/<filename> - Delete file" << std::endl;
std::cout << " GET /files - List of all files" << std::endl;

app.port(8080).multithreaded().run();

return 0;
}