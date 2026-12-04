#pragma once

#include <string>

#include "Clock.h"
#include "Controls.h"
#include "Render.h"
#include "Vfd.h"
#include "VfdRender.h"
#include "meter/Engine.h"

#include <FFGLSDK.h>

/**
	The plugin: four audio meters, each with the ballistics its standard
	specifies, drawn at the output's own raster.

	This class is the wiring. Everything that decides anything is elsewhere and
	is testable without a host, and in three of the four cases without any GL at
	all:

	  `meter/Standards`  the quoted figures, and the constants solved from them
	  `meter/Movement`   the four instruments, as differential equations
	  `meter/Engine`     those instruments integrated at an oversampled rate
	  `Audio`            the host's spectrum, and what is assumed about it
	  `Shaders`          coverage, from geometry the CPU already decided
	  `Render`           one triangle into the host's framebuffer

	## Per frame

	`ProcessOpenGL` reads the spectrum, hands the engine the host's clock, and
	then calls `BuildFrame`, which turns the engine's published state and the
	parameter cache into a `Frame` in the shader's units -- pixels, y downward.
	`BuildFrame` is `const` and touches no GL, which is how `ndtest --pixels`
	gets at the exact geometry the shader was given.

	## The order of the two clocks

	`SetTime` is a host's word for where the composition is, in a unit FFGL
	never names. `Clock` measures that unit rather than assuming it, and the
	engine is handed the result in seconds. Nothing downstream of `Clock` ever
	sees a host time, which matters here more than in most of the fleet: every
	ballistic constant in this plugin is a duration, so a clock reading a
	thousand times fast does not make the meters look wrong, it makes them look
	instantaneous -- which is indistinguishable from a meter with no ballistics
	at all, and therefore from the plugin having no point.
*/
namespace needle
{
class NeedlePlugin : public CFFGLPlugin
{
public:
	NeedlePlugin();
	~NeedlePlugin() override = default;

	FFResult InitGL( const FFGLViewportStruct* vp ) override;
	FFResult ProcessOpenGL( ProcessOpenGLStruct* pGL ) override;
	FFResult DeInitGL() override;

	FFResult SetFloatParameter( unsigned int index, float value ) override;
	float    GetFloatParameter( unsigned int index ) override;

	FFResult SetTextParameter( unsigned int index, const char* value ) override;
	char*    GetTextParameter( unsigned int index ) override;

	FFResult SetTime( double time ) override;

	/// The settings the current parameters mean, in physical units.
	Settings CurrentSettings() const;

	/// The Frame the next ProcessOpenGL would draw at this size: the same code
	/// path, without a context.
	Frame BuildFrame( int width, int height ) const;

	/// Read the host's spectrum into one amplitude, the way the frame path
	/// does. Public so the harness can confirm what it injected arrived.
	float InputLevel() const;

	/// Where the meters' level came from on the last `AdvanceEngine`.
	enum class Feed : int
	{
		HostFft,///< Audio Input = None: the host's spectrum, under Bin Law
		Device, ///< a capture device is delivering: `vfd::MeterLevels`
		Down,   ///< a device is chosen and is not delivering: the meters rest
	};
	Feed MeterFeed() const { return mFeed; }

	/// Advance the engine one host frame. `ProcessOpenGL` calls this; the
	/// harness calls it directly when it wants no GL involved.
	void AdvanceEngine( double hostSeconds );

	/// The frame path's first step: read the host's last `SetTime` through
	/// `Clock` and return the engine's seconds. `ProcessOpenGL` begins with
	/// `AdvanceEngine( TickClock() )`; `ndtest --hostclock` makes the same two
	/// calls with no GL, on a clock a host's timing is scripted into.
	double TickClock();
	const char* ClockUnit() const { return mClock.Unit(); }

	/// What the output's alpha means. **Straight, by default and for every
	/// FFGL host**: Resolume reads a source's output as straight alpha (the
	/// fleet measured a source's 0.5 arriving as 64 when it was written
	/// premultiplied). Only a compositor that wants premultiplied colour asks
	/// for it -- the browser demo, whose WebGL canvas is premultiplied.
	void SetPremultipliedOutput( bool premultiplied );

	const Engine& EngineState() const { return mEngine; }

	/// For the harness, which sends seconds and wants the movement where the
	/// arithmetic says it is rather than where a wall clock put it.
	void ForceSecondsClock() { mClock.ForceSeconds(); }

	/// Screen pixels for a point in a unit's local frame. The inverse of what
	/// the shader does, and the only supported way for a test to turn the
	/// geometry in a `Frame` into somewhere to probe.
	static void LocalToScreen( const Unit& unit, float lx, float ly, float& sx, float& sy );

	/// Show only the controls the current Type and Standard can reach, and
	/// tell the host when `raise` is set. See Controls.h, "Hidden is not dead".
	void ApplyVisibility( bool raise );

	// -- the VFD (Type 4; specs/SPEC-needle-vfd.md) --------------------------
	/// Is Type the VFD? Read before anything consults the meter engine.
	bool IsVfd() const;
	/// What the VFD display is told this frame, in physical units.
	vfd::DisplaySettings VfdSettings() const;
	/// One VFD frame without GL: earshot run (the first call builds its
	/// Engine and lists the devices), the display advanced. `ProcessOpenGL`
	/// calls it on VFD frames only. The one other caller of earshot is
	/// `AdvanceEngine`, and only when Audio Input names a device: a meter on
	/// None never reaches it.
	void AdvanceVfd( double hostSeconds );
	/// The VFD picture the next frame would draw, without a context.
	vfd::Picture BuildVfdPicture( int width, int height ) const;
	vfd::Input&         VfdInput() { return mVfdInput; }
	const vfd::Display& VfdDisplay() const { return mVfdDisplay; }

private:
	int OptionIndex( unsigned int param, int count ) const;
	int ReadBins( float* bins ) const;
	Feed mFeed = Feed::HostFft;

	float mParams[ PT_COUNT_ ] = {};

	Renderer mRenderer;

	vfd::Input    mVfdInput;   ///< constructed here; touches no device until a VFD frame
	vfd::Display  mVfdDisplay;
	vfd::Renderer mVfdRenderer;///< compiled on the first VFD frame
	double        mVfdSeconds   = 0.0;///< the host clock of the last VFD frame
	int           mVfdMenuShown = 0;  ///< the Input list count the host was last told
	int           mVfdWidth = 0, mVfdHeight = 0;
	bool          mRescanHeld = false;
	void          PublishVfdMenu( bool raise );
	Clock    mClock;
	Engine   mEngine;

	/// Which instance this is within the host process; several clips of this
	/// plugin can live in one composition and their log lines would otherwise
	/// interleave into one account of a plugin that contradicts itself.
	int         mInstanceId = 0;
	std::string mTag;

	bool   mGlReady      = false;
	bool   mHostTimeSeen = false;
	double mHostTime     = 0.0;
};

} // namespace needle
