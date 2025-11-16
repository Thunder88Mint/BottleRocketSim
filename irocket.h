#ifndef IROCKET_H
#define IROCKET_H


class IRocket
{
public:
    virtual ~IRocket() = default;

    virtual void step(double dt) = 0;
    virtual void reset() = 0;

    virtual double get_mass() const = 0;
    virtual double get_altitude() const = 0;
    virtual double get_velocity() const = 0;
    virtual double get_acceleration() const = 0;

};

#endif // IROCKET_H
