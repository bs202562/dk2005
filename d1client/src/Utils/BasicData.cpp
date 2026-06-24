/*-----------------------------------------------------------------------------

	BasicData.h

	Basic data class.

	2000.7.29. KJTINC

-----------------------------------------------------------------------------*/

#include "BasicData.h"

//----------------------------------------------------------------------------
// Class Point
//----------------------------------------------------------------------------
Point::Point(int _x, int _y)
{
    x = _x;
    y = _y;
}

void	Point::Set(int _x, int _y)
{
    x = _x;
    y = _y;
}
void	Point::operator=(int val)
{
    x = val;
    y = val;
}


//----------------------------------------------------------------------------
// Class Rect
//----------------------------------------------------------------------------
Rect::Rect(int _x, int _y, int _w, int _h)
{
    x = _x;
    y = _y;
    w = _w;
    h = _h;

    left = _x;
    top = _y;
    right = _x + _w;
    bottom = _y + _h;		
}

void	Rect::XY(int _x, int _y){
    x = _x;
    y = _y;

    left = _x;
    top = _y;
}
void	Rect::WH(int _w, int _h)
{
    w = _w;
    h = _h;

    right = x + _w;
    bottom = y + _h;
}
void	Rect::Set(int _x, int _y, int _w, int _h)
{
    x = _x;
    y = _y;
    w = _w;
    h = _h;

    left = _x;
    top = _y;
    right = _x + _w;
    bottom = _y + _h;
}
void	Rect::operator=(int val)
{
    x = val;
    y = val;
    w = val;
    h = val;

    left = x;
    top = y;
    right = x + w;
    bottom = y + h;
}
void	Rect::operator=(Point &point)
{
    x = point.x;
    y = point.y;

    left = x;
    top = y;
}
void	Rect::operator+=(Point &point)
{
    x += point.x;
    y += point.y;

    left = x;
    top = y;
}

bool Rect::IsInRect(int tmpx, int tmpy) const
{
    return ( (tmpx >= this->x) && (tmpx < (this->x + this->w)) && (tmpy >= this->y) && (tmpy < (this->y + this->h)) ) ? true : false;
}
/*
bool IsInRect(const Point *p) {
    return ( (p->x >= x) && (p->x < (x + w)) && (p->y >= y) && (p->y < (y + h)) ) ? true : false;
}

bool IsInRect(Point *p) {
    return ( (p->x >= x) && (p->x < (x + w)) && (p->y >= y) && (p->y < (y + h)) ) ? true : false;
}
*/
bool Rect::IsInRect(const Point &p) const
{
    return ( (p.x >= this->x) && (p.x < (this->x + this->w)) && (p.y >= this->y) && (p.y < (this->y + this->h)) ) ? true : false;
}

int	Rect::Left() const 
{
    return this->x;
}
int	Rect::Right() const 
{
    return this->x + this->w;
}
int	Rect::Up() const
{
    return this->y;
}
int	Rect::Down() const
{
    return this->y + this->h;
}
