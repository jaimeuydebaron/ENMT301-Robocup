## Structure
### Basic Function
1. Moving
2. Sensing
	- Wall
	- Weight
	- Obstacle (anything else)
3.  Collecting mechanism
### Complex Function
1. Navigation
	- Return base
2. Weight Collecting/Dropping
	- Weight ID
	- Gate Control
## Modularization
main -> mode *no trust* -> state -> task -> base module -> physical module
Main Function 

Running mode - 2 mins (Scheduler 1)
Motors:
collecting motors
driving motors 

Sensor:
Internal sensor 
External Sensor 

Final Countdown - 30s (Scheduler 2)

## Files
Using .cpp files .h files and .ino

[[Wall Following]]
[[Photomapping]]