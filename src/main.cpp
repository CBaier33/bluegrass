#include <iostream>
#include <string>
#include <vector>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/loop.hpp>
#include <ftxui/component/component.hpp>

using namespace ftxui;

class OptionsMenu {
  public:
    int button_count;
    std::vector<Component> buttons;

    void addButton() {
      buttons.push_back(Button("new "+std::to_string(button_count++), []{}));
    }

    Component getLast() {
      return buttons.back();
    }

    OptionsMenu() {
      button_count = 0;
      buttons = {};
    }
};


int main() {

  auto screen = ScreenInteractive::Fullscreen();

  std::string device_button_label = "(d) devices";
  auto device_button = Button(&device_button_label, []{});

  std::string scan_button_label = "(s) scan";
  auto scan_button = Button(&scan_button_label, []{});

  std::string power_button_label = "(b) poweron";
  auto power_button = Button(&power_button_label, [&] {});

  OptionsMenu options_menu;

  auto new_menu = Container::Vertical({
      options_menu.buttons
  });

  auto tab_menu = Container::Horizontal({
    device_button,
    scan_button,
    power_button,
  });

  auto layout = Container::Vertical({
      tab_menu,
      new_menu
  });

  auto display = Renderer(layout, [&]() {
    int width = screen.dimx();
    int height = screen.dimy();

    int box_width = width * 0.8;
    int box_height = height * 0.8;

    return vbox({
      tab_menu->Render() | hcenter,
      separator(),
      new_menu->Render() | flex | frame
    })  | size(WIDTH, EQUAL, box_width)
        | size(HEIGHT, EQUAL, box_height)
        | border
        | hcenter
        | vcenter;
  });

  auto app = CatchEvent(display, [&](Event event) {
      if (event == Event::Character('n')) {
        options_menu.addButton();
        new_menu->Add(options_menu.getLast());
        return true;
      }
      return false;
    });

  screen.Loop(app);

  return 0;
}
