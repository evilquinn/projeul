
#include <FL/Fl.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Double_Window.H>
#include <FL/Fl_Grid.H>
#include <format>
#include <utility>
#include <vector>

typedef int unit_type;
using unit_pair = std::pair<unit_type, unit_type>;

unit_pair index_to_pair(const size_t i, const unit_pair button_axis)
{
    return { i % button_axis.first, i / button_axis.second };
}

struct button_data
{
    Fl_Button* ptr_;
    std::string text_;
};

int main(int argc, char** argv)
{
    const unit_pair button_axis = { 9, 9 };
    const unit_pair button_size{ 125, 125 };
    const size_t num_buttons = button_axis.first * button_axis.second;

    const auto title      = std::format("{}x{} Fl_Grid with Buttons", button_axis.first, button_axis.second);
    Fl_Double_Window* win = new Fl_Double_Window(
        button_axis.first * button_size.first, button_axis.second * button_size.second, title.c_str());
    Fl_Grid* grid = new Fl_Grid(0, 0, win->w(), win->h());
    grid->layout(button_axis.first, button_axis.second, 0, 0);
    grid->color(FL_WHITE);
    std::vector<button_data> button_array;
    for (size_t i = 0; i < num_buttons; ++i)
    {
        auto& button = button_array.emplace_back();
        auto pos     = index_to_pair(i, button_axis);
        button.text_ = std::format("button at {{ {}, {} }}", pos.first, pos.second);
        button.ptr_  = new Fl_Button(0, 0, 0, 0, button.text_.c_str());
        button.ptr_->box(FL_BORDER_FRAME);
        grid->widget(button.ptr_, pos.first, pos.second);
    }
    // grid->show_grid(1);     // enable to display grid helper lines
    grid->end();
    win->end();
    win->resizable(grid);
    win->size_range(300, 100);
    win->show(argc, argv);
    return Fl::run();
}
