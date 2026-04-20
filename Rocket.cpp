#include <iostream>
#include <cmath>

//Functions
double computeweight(double mass, double g);


int main(){
    std::cout << "Rocket Launch!\n";
    std::cout << "Time, Height, Acceleration, Velocity\n";
    
    //Initialize constants
    const double g = 9.81; //gravity, meters/second/second
    const double rho = 1.225; //kilograms/m^3
    const double Cd = 0.5; //Drag coefficient
    const double dry_mass = 100; //kilograms, mass of rocket minus fuel
    const double burn_rate = 5; //kilograms/second, fuel burn rate
    double const f_thrust = 1500; //Newtons, force of thrust
    const double A = 0.05; //m^2, rocket frontal area

    //Initialize variables
    double time = 0.0; //seconds, time since launch
    double dt = 0.1; //seconds, time step
    double a = 0; //meters/second^2, initialize acceleration of the rocket
    double v = 0; //meters/second, initialize rocket velocity
    double y = 0; //meters, initialized vertifcal location of rocket
    double rocket_mass = 0; //kilograms, initialize mass of the rocket
    double fuel_mass = 50; //kilograms, mass of fuel
    double f_weight = 0; //Newtons, weight of rocket
    double f_drag = 0; //Newtons, force of drag
    double f_net = 0;

    rocket_mass = dry_mass + fuel_mass;
    f_weight = computeweight(rocket_mass, g);
    f_drag = rho*v*v*Cd*A/2;
    f_net = f_thrust - f_weight - f_drag;
    a = f_net / rocket_mass;

    while (true){
        v += a * dt;
        y += v * dt;

        if(y<0){
            break;
        }

        //Compute Drag
        f_drag = rho*v*v*Cd*A/2;
        if (v<0){
            f_drag = -f_drag;
        }

        //Check for burnout
        if (fuel_mass > 0){ //Engines Burning
            fuel_mass -= burn_rate * dt;

            if (fuel_mass < 0){
                fuel_mass = 0;
            }

            rocket_mass = dry_mass + fuel_mass;
            f_weight = rocket_mass * g;
            f_net = f_thrust - f_weight - f_drag;
            a = f_net / rocket_mass;
        }
        else{ //Burnout
            fuel_mass = 0;
            rocket_mass = dry_mass + fuel_mass;
            f_weight = rocket_mass * g;
            f_net = -(f_weight - f_drag);
            a = f_net / rocket_mass;
            }
       
        time += dt;
        std::cout << time << ", " << y << ", " << a << ", " << v << "\n";
    }

    return 0;
}


double computeweight(double f_mass, double g){
	return f_mass * g;
}
