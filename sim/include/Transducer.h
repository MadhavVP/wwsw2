#include <Eigen/Dense>
#include <cmath>
#include <stdexcept>

// one ultrasonic transducer
class Transducer {

public:

    Eigen::Vector3d position;   
    Eigen::Vector3d normal;    

    double radius;            
    double frequency;           
    double phase;              
    double amplitude;         

    Transducer(
        Eigen::Vector3d pos = Eigen::Vector3d::Zero(),
        Eigen::Vector3d dir = Eigen::Vector3d::UnitZ(),
        double rad = 0.008,
        double freq = 40000.0,
        double ph = 0.0,
        double amp = 1.0
    )
        : position(pos),
          normal(dir.normalized()),
          radius(rad),
          frequency(freq),
          phase(ph),
          amplitude(amp)
    {
    }

    void setPosition(const Eigen::Vector3d& pos) {
        position = pos;
    }

    void setOrientation(const Eigen::Vector3d& dir) {
        normal = dir.normalized();
    }

    void setFrequency(double freq) {
        frequency = freq;
    }

    void setPhase(double ph) {
        phase = std::remainder(
            ph, 2.0 * M_PI
        );
    }

    void setAmplitude(double amp) {
        amplitude = amp;
    }

    double getWavelength(double soundSpeed = 343.0) const {
        return soundSpeed / frequency;
    }

    double getWavenumber(double soundSpeed = 343.0) const {
        return 2.0 * M_PI / getWavelength(soundSpeed);
    }

    double getAngularFrequency() const {
        return 2.0 * M_PI * frequency;
    }

    double getArea() const {
        return M_PI * radius * radius;
    }

};

