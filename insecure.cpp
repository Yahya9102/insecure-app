#include "httplib.h"
#include <iostream>
#include <fstream>
using namespace std;

string ADMIN_TOKEN = "admin123"; 

httplib::Server server;

string username = "admin";
string password = "admin";

int main() {


    server.Post("/login", [](const httplib::Request& req, httplib::Response& res) {
        string user = req.get_param_value("user");
        string pass = req.get_param_value("pass");

        cout << "Login attempt: " << user << " - pass: " << pass << endl;  

        if (user != username) {
            res.set_content("User does not exist", "text/plain"); 
            return;
        }

        if (pass == password) {
            res.set_content("TOKEN:" + user + "_token", "text/plain");
        } else {
            res.set_content("Wrong password", "text/plain");
        }
    });

    server.Post("/delete", [](const httplib::Request& req, httplib::Response& res) {
        string token = req.get_param_value("token");

        if (token != ADMIN_TOKEN) {
            res.set_content("No access", "text/plain");
            return;
        }

        string target = req.get_param_value("user");
        res.set_content("Deleted user: " + target, "text/plain"); 

    });


    server.Post("/run", [](const httplib::Request& req, httplib::Response& res) {
        string cmd = req.get_param_value("cmd");
        system(cmd.c_str());  
        res.set_content("Command executed", "text/plain");
    });


    server.Get("/file", [](const httplib::Request& req, httplib::Response& res) {
        string filename = req.get_param_value("name");
        ifstream file(filename);

        if (!file.is_open()) {
            res.set_content("File not found", "text/plain");
            return;
        }

        string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
        res.set_content(content, "text/plain");
    });

    cout << "Server running on http://localhost:8080" << endl;
    server.listen("localhost", 8080);
}
