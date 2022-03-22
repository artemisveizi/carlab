# NAVIGATION
Lab notes on experimentation for navigation control.

## Line Selection
We look at the 10th and 55th lines to be read by the camera on each frame. Because this camera does and interlaced read, these are roughly near the top and middle of the frame. Because our camera is mounted upside down, this corresponds to the real-world bottom and middle of the camera's field of view (from our perspective). We have angled the camera relatively high to account for this line selection, and so that the camera will begin to adjust relatively early to the line so it doesn't lose the track due to turning too late.

A major reason why we angled it upwards is that our servo only turns from -45&deg; to 45&deg;. As a result, we need to start and complete the turns relatively early to stay on track. With a wider angle adjustment on the servo, this would not be as necessary since the car's position could be adjusted more drastically. 

## PID Parameters
No derivative control: Loses the line a lot, takes turns too wide or not well.
High derivative control: swerves too much on straight lines, careens to switch tracks.

No integral control: sometimes switches tracks at intersections.
Little integral control: doesn't switch tracks at intersections, but slows down too much at turning points in track.

| (Kp, Ki, Kd) | Notes |
| :----------- | :---- |
| (85, 0, 40) | Good, drives quickly, but also switches tracks at intersections and swerves a little on straight <br />portions of track. |
| (85, 1, 40) | Better at intersections, but too slow around turns. |
| (85, 0.5, 40) | Better than Ki = 1, but sometimes loses the track and doesn't have the same consistency at <br />intersections. |

## Staying on one track
Don't throw away any line reads: no way to guarantee you only throw away the necessary ones.

Use integral control: want to avoid large variations in steering since track changes gradually, and intersections don't.

Use only a little bit of integral control, or it will slow down too much.

Maybe only turn on integral control when derivative term is high --> adjust integral parameter, Ki, based on size of derivative term.\
If the derivative term is large, that indicates that some major change has occurred on the track; the last error was reasonably small, and this new error is very large by comparison.
* This corresponds to the car following the track well, and then seeing an intersection and thinking it has a large error in position.
* In reality, it is still following the track well, and does not need to respond proportionally to this change in error. In fact, it should probably ignore this error altogether.

**Attempt 1**\
Don't use integral control if derivative control is reasonable.
<code>if (dControl < 10.0 || dControl > -10.0) { iControl = 0; }</code>\
*10.0 threshold selected arbitrarily, needs testing*
  
Selecting a reasonable threshold still fails; just leave iControl as is. It seems like the problem is that too much error is accumulated in the integral term.
  
**Attempt 2**\
Use consistent integral control, but reset the integral of the error if it gets too large (reset to zero or hold at a certain threshold).
  
Things to try:
* No derivative control
* Slow down
* Less proportional control

  WORKING PARAMS: (65.0, 1.45, 25.0), 26, 45
    23, 43
