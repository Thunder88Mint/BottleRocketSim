#ifndef IROCKET_H
#define IROCKET_H


class IRocket
{
public:
    virtual ~IRocket() = default;

    virtual void initialize() = 0;
    virtual void step(double dt) = 0;
    virtual void reset() = 0;

    virtual double getMass() const = 0;
    virtual double getAltitude() const = 0;
    virtual double getVelocity() const = 0;
    virtual double getAcceleration() const = 0;

};

#endif // IROCKET_H
