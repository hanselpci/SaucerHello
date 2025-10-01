#include <saucer/smartview.hpp>

coco::stray start(saucer::application *app)
{
    auto window  = saucer::window::create(app).value();
    auto webview = saucer::smartview<>::create({.window = window});

    window->set_title("Saucer Add Demo");
    //window->set_size({400, 200});
    webview->set_url("/web/index.html");
    //webview->set_url("https://saucer.app");

    // Register bridge function 'add'
    webview->expose("add", [](double a, double b) {
        return a + b;
    });

    // webview->set_dev_tools(true);
    window->show();

    co_await app->finish(); // Resolved when the last window is closed.
}

int main()
{
    return saucer::application::create({.id = "example"})->run(start);
}