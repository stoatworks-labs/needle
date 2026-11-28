#pragma once

/**
    What time it is, in seconds, whatever the host thinks it is sending.

    **FFGL never says what unit `SetTime` arrives in, and hosts disagree.**
    Resolume sends *milliseconds* -- measured live at 20.0 per frame at its 50fps,
    and the SDK's own Particles sample divides by 1000 -- while an offline harness
    naturally sends seconds. Reading the value raw is exactly right on the host
    that gets tested and a thousand times fast on the host that matters, which is
    precisely how this stays hidden until someone loads the plugin in Arena and
    every animation is a strobe.

    The fleet paid for this once already: the same bug was repaired across
    fourteen repos after the fact.

    ## Measured, not guessed

    Carried from flipbook, whose earlier version guessed the unit from the
    magnitude of one frame delta and had three holes: a delta between 0.5 and 2.0
    decided nothing, a burst of sub-millisecond frames at load -- a thumbnail
    render on a quick GPU -- locked it to "seconds" for the session, and while
    undecided it assumed seconds, which is the millisecond host's wrong answer.

    So this measures. `steady_clock` says how much real time passed, the host says
    how much host time passed, and the ratio names the unit outright. Nothing
    plausible sits between 1 and 1000, so both bands are wide and a frame fitting
    neither does not vote at all. Several frames must agree before it locks, so
    one odd frame -- the first after a seek -- cannot decide it alone.

    Until it is settled, and for a host that never calls `SetTime`, the real
    clock is used: wrong in origin, right in rate.

    ## The switch is not a jump

    `Seconds()` carries on from where the real clock had got to when the unit
    is settled, and moves by the host's own steps from there. Resolume's clock
    is not zero at the start: on the Mac it read 88,113,550 ms a minute after
    launch (24.5 hours). Reading that raw the moment the unit was settled
    handed the engine one interval of 88,113 seconds, clamped to
    `kMaxFrameSeconds`: a quarter of a second of ballistics in one frame,
    about the fifth after every instance began -- most of a VU's 300 ms swing
    from rest, gone in one step, on the host that matters and on no harness.
    `ndtest --hostclock` holds it. A clock forced to seconds before its first
    reading (the harness) is used exactly as the host sends it, so a check can
    still ask what host 499 000 s draws.
*/
namespace needle
{
class Clock
{
public:
	/// Call once per frame, before reading `Seconds()`. `hostTime` is whatever
	/// the host last handed to `SetTime`, or negative if it never has.
	void Tick( double hostTime, bool hostTimeSeen );

	/// Elapsed time in real seconds.
	double Seconds() const { return mSeconds; }

	/// "milliseconds", "seconds", or "undecided" -- for the log and the harness.
	const char* Unit() const;

	/// Force a unit, for the offline harness, where guessing is noise.
	void ForceSeconds() { mScale = 1.0; mForced = true; }

	/// For the harness only: read the "real" clock from here instead of
	/// steady_clock, so a host's frame timing can be scripted. Null restores
	/// steady_clock. Process-wide; the plugin never calls it.
	using WallSource = double ( * )();
	static void SetWallForTest( WallSource source );

private:
	static constexpr int kVotesNeeded = 4;

	double mScale        = 0.0;///< 0 until decided; then 1.0 or 0.001
	double mSeconds      = 0.0;
	double mWallStart    = -1.0;
	double mLastRaw      = -1.0;
	double mLastWall     = -1.0;
	double mOffset       = 0.0;  ///< added to the host's reading so the switch is not a jump
	bool   mOnHost       = false;///< Seconds() follows the host's clock
	bool   mWallUsed     = false;///< Seconds() has followed the real clock
	int    mSecondsVotes = 0;
	int    mMillisVotes  = 0;
	bool   mForced       = false;
};

} // namespace needle
