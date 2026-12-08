#include "rasta.h"

Rasta::Rasta(Display& display) : display_(display)
{
}

void Rasta::set_pixel(int x, int y, std::uint32_t color)
{
    display_.set_pixel(x, y, color);
}
