// IPrintable.h
#ifndef IPRINTABLE_H
#define IPRINTABLE_H

// Інтерфейс для друку інформації
class IPrintable
{
public:
    virtual ~IPrintable() = default;
    virtual void print() const = 0;
};

#endif