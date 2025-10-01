#include <windows.h>
#include <saucer/smartview.hpp>
#include <iostream>
#include <string>

std::string getExecutablePath()
{
    char path[MAX_PATH];

    GetModuleFileNameA(NULL, path, MAX_PATH);

    auto path_str = std::string(path);
    auto pos = path_str.find_last_of("\\");
    if (pos != std::string::npos)
    {
        return path_str.substr(0, pos + 1);
    }
    else
    {
        return path_str; // No backslash found, return the whole path
    }
}

std::string getCurrentPath()
{
    char path[MAX_PATH];
    GetCurrentDirectory(MAX_PATH, path);
    return std::string(path);
}

coco::stray start(saucer::application *app)
{
    auto app_path = getExecutablePath();
    std::cout << "Current working directory: " << getCurrentPath() << std::endl;
    std::cout << "Executable path: " << app_path << std::endl;

    auto window = saucer::window::create(app).value();
    auto webview = saucer::smartview<>::create({.window = window});

    window->set_title("Saucer Add Demo");
    // window->set_size({400, 200});
    webview->set_url(app_path + "/web/index.html");
    // webview->set_url("https://saucer.app");

    // Register bridge function 'add'
    webview->expose("add", [](double a, double b)
                    { return a + b; });

    webview->set_dev_tools(true);
    window->show();

    co_await app->finish(); // Resolved when the last window is closed.
}

int main()
{
    return saucer::application::create({.id = "example"})->run(start);
}