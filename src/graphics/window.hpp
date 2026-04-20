#ifndef WINDOW_HPP
#define WINDOW_HPP

class Window
{
public:
    void Initialize(int width, int height, const char *title);
    void Free();
};

#endif