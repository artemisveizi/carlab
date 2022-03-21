# NAVIGATION
Lab notes on experimentation for navigation control.

## PID Parameters
No derivative control: Loses the line a lot, takes turns too wide or not well.
High derivative control: swerves too much on straight lines, careens to switch tracks.

No integral control: sometimes switches tracks at intersections.
Little integral control: doesn't switch tracks at intersections, but slows down too much at turning points in track.

| (Kp, Ki, Kd) | Notes |
| :------- | :---- |
| (85, 0, 40) | Good, drives quickly, but also switches tracks at intersections and swerves a little on straight portions of track. |
| (85, 1, 40) | Better at intersections, but too slow around turns. |
| (85, 0.5, 40) | Better than Ki = 1, but sometimes loses the track and doesn't have the same consistency at intersections. |

## Staying on one track
Don't throw away any line reads: no way to guarantee you only throw away the necessary ones.

Use integral control: want to avoid large variations in steering since track changes gradually, and intersections don't.

Use only a little bit of integral control, or it will slow down too much.

Maybe only turn on integral control when derivative term is high --> adjust integral parameter, Ki, based on size of derivative term.\
If the derivative term is large, that indicates that some major change has occurred on the track; the last error was reasonably small, and this new error is very large by comparison.
* This corresponds to the car following the track well, and then seeing an intersection and thinking it has a large error in position.
* In reality, it is still following the track well, and does not need to respond proportionally to this change in error. In fact, it should probably ignore this error altogether.
