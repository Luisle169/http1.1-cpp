#include <fstream>
#include <sstream>
#include <cstring>  
#include <cerrno>
#include <filesystem>

namespace fs = std::filesystem;
class Router {
public:
    HttpResponse route(const HttpRequest& req) {

        std::string username;
        bool logged = isLoggedIn(req, username);

        // ================= HOME =================
        if (req.path == "/") {
            if (!logged) {
                return redirect("/login");
            }
            return loadPage("../../build/pages/home.html");
        }

        // ================= LOGIN PAGE =================
        if (req.path == "/login" && req.method == "GET") {
            return loadPage("../../build/pages/login.html");
        }

        // ================= LOGIN SUBMIT =================
        if (req.path == "/login" && req.method == "POST") {
            return handleLogin(req);
        }

        // ================= LOGOUT =================
        if (req.path == "/logout") {
            return handleLogout();
        }
        // ========= REGISTER PAGE =========
if (req.path == "/register" && req.method == "GET") {
    return loadPage("../../build/pages/register.html");
}

// ========= REGISTER SUBMIT =========
if (req.path == "/register" && req.method == "POST") {
    return handleRegister(req);
}


        return HttpResponse(404, "<h1>404 Not Found</h1>");
    }
    
        

private:
    // ---------- LOGIN ----------
     HttpResponse handleLogin(const HttpRequest& req) {
        std::string user = extract(req.body, "username");
        std::string pass = extract(req.body, "password");

        if (!checkUser(user, pass)) {
            return HttpResponse(401,
                "<h1>Login failed</h1><a href='/login'>Try again</a>");
        }

        HttpResponse res = redirect("/");
        res.setHeader(
            "Set-Cookie",
            "logged_in=1; username=" + user + "; Path=/"
        );
        return res;
    }

    // ---------- LOGOUT ----------
    HttpResponse handleLogout() {
        HttpResponse res = redirect("/login");
        res.setHeader(
            "Set-Cookie",
            "logged_in=0; Path=/; Max-Age=0"
        );
        return res;
    }
    //===================REGISTER====================
    HttpResponse handleRegister(const HttpRequest& req) {
        std::string user = extract(req.body, "username");
        std::string pass = extract(req.body, "password");

    if (user.empty() || pass.empty()) {
        return HttpResponse(400, "<h1>Invalid input</h1>");
    }

    // Kiểm tra user đã tồn tại chưa
    if (userExists(user)) {
        return HttpResponse(409,
            "<h1>User already exists</h1><a href='/register'>Try again</a>");
    }

    // Lưu user
    std::ofstream f("users.txt", std::ios::app);
    f << user << ":" << pass << "\n";

    // Auto login
    HttpResponse res = redirect("/");
    res.setHeader(
        "Set-Cookie",
        "logged_in=1; username=" + user + "; Path=/"
    );
    return res;
}

    // ---------- REDIRECT ----------
     HttpResponse redirect(const std::string& path) {
        HttpResponse res(302, "");
        res.setHeader("Location", path);
        return res;
    }

    // ---------- LOAD FILE ----------
    HttpResponse loadPage(const std::string& file) {
        std::ifstream f(file);
        if (!f.is_open()) {
            try {
                fs::path currentPath = fs::current_path();
                std::string pathString = currentPath.string();
                std::cout << "Current path is: " << pathString << std::endl;
                } catch (const fs::filesystem_error& e) {
                    std::cerr << "Filesystem error: " << e.what() << std::endl;
                    std::cerr << "Cannot open file: " << file << std::endl;
                    return HttpResponse(500, "<h1>500 Internal Server Error</h1>");
        }
    }
        std::stringstream ss;
        ss << f.rdbuf();
        return HttpResponse(200, ss.str());
    
    }
        
    // ---------- COOKIE CHECK ----------
    bool isLoggedIn(const HttpRequest& req, std::string& username) {
        auto it = req.headers.find("Cookie");
        if (it == req.headers.end())
            return false;

        const std::string& cookie = it->second;

        if (cookie.find("logged_in=1") != std::string::npos) {
            auto pos = cookie.find("username=");
            if (pos != std::string::npos)
                username = cookie.substr(pos + 9);
            return true;
        }
        return false;
    }
    std::string extract(const std::string& body, const std::string& key) {
        auto pos = body.find(key + "=");
        if (pos == std::string::npos) return "";

        pos += key.size() + 1;
        auto end = body.find("&", pos);
        return body.substr(pos, end - pos);
    }

    bool userExists(const std::string& user) {
        std::ifstream f("users.txt");
        std::string line;
        while (std::getline(f, line)) {
            if (line.rfind(user + ":", 0) == 0)
                return true;
        }
        return false;
    }

    bool checkUser(const std::string& user, const std::string& pass) {
        std::ifstream f("users.txt");
        std::string line;
        while (std::getline(f, line)) {
            if (line == user + ":" + pass)
                return true;
        }
        return false;
    }
};
