#pragma once

/**
	The host's spectrum: the level the meters read when Audio Input is None,
	what was assumed about it, and what a measurement has since said.

	## Two inputs

	  * **Audio Input = None (the default): Resolume's `FF_USAGE_FFT` buffer**,
	    64 float bins, once per rendered frame. That is the entire audio surface
	    FFGL 2.1 offers a plugin -- no RMS parameter, no peak parameter, no
	    sample stream -- so a level has to be made out of a spectrum. This file
	    is that path.
	  * **Audio Input = a capture device: the samples themselves**, through
	    earshot (`vfd::Input`, `vfd::MeterLevels` in Vfd.h). A level that is a
	    level: a rectified average for the VU and the eye, a sample peak for
	    the PPM and the bargraph, left and right for a Stereo Pair. Nothing
	    below applies to it. It is opt-in because it opens an audio device.

	## The level on the host path: an RMS over the bins

	The level is the **root mean square over the bins** -- `sqrt( sum b^2 / n )`
	-- which is exactly what the FFGL SDK's own `ffglqs::Audio::Update` calls the
	"global volume ... between 0.0 and 1.0" (external/ffgl/source/lib/
	ffglquickstart/FFGLAudio.cpp). Every bin at 1.0 reads 0 dBFS, and one bin of
	1.0 on its own reads 20.log10(1/8) = -18.06 dBFS. `ndtest --defaults` holds
	the law to `ffglqs::Audio` itself, so the two cannot drift apart.

	v0.1.0 and v0.1.1 took the root of the plain SUM, the same number 18.06 dB
	higher (the 8 is the root of 64). The first report from a real Resolume rig
	(needle#1, 2026-10-09) pinned the needle until Reference Level was at its
	0 dBFS stop, so the SDK's footing was taken instead.

	## What was assumed, and what Resolume's bins turned out to be

	This file used to say three things were unknown -- whether a bin is a
	magnitude or a power, where full scale is, and where the bins sit in
	frequency -- and that the level was immune to the third "by Parseval": a sum
	of squares over every bin is the signal's power however the bins are laid
	out. That argument needs the bins to be an orthonormal transform of the
	block. **They are not.** earshot's hostprobe measured Arena 7.29.0 on
	2026-11-19 (earshot's AGENTS.md, "Resolume's 64 bins, measured"):

	  * 64 linear bins of 375 Hz, 0-24 kHz at the engine's 48 kHz;
	  * **magnitudes**, linear in amplitude (so Bin Law's default is the right
	    one for Resolume), of the mono sum (L + R) / 2;
	  * a sine of amplitude A reads 0.25-0.263 A in its one bin;
	  * each bin fits the SUM OF THE MAGNITUDES of 16 fine bins of a
	    2048-point Hann FFT (inferred from how a tone on a boundary splits);
	  * a new spectrum about every 43 ms, held in between.

	What that does to `sqrt( sum b^2 / 64 )`:

	  * **A tone reads 29.7 dB low.** A full-scale 1 kHz sine is one bin of
	    0.2627: 20.log10( 0.2627 / 8 ) = -29.67 dBFS. That is the v0.2.0
	    session's "the VU near -20 at the defaults", and it is a fixed offset:
	    Reference Level and Sensitivity take it out.
	  * **Noise reads about 6.4 dB higher than a tone of the same RMS.** Summing
	    magnitudes inside a bin adds a tone's one line once and a noise's
	    sixteen incoherent lines sixteen times over; computed from the inferred
	    grouping (white +6.4, pink +6.5), not measured. No one setting of
	    Reference Level can be right for both, so on this path the calibration
	    depends on the programme. That is the limit of the host path, and the
	    reason the device path exists.

	## What the host path is NOT

	It is **not a sample-peak detector**, and it cannot be. A magnitude spectrum
	has no phase, so the time-domain peak inside the block is not recoverable
	from it. On this path the PPM and the bargraph are driven by a block RMS:

	  * on a sine they differ from a real PPM by the crest factor of a sine,
	    3.01 dB;
	  * on anything with a higher crest factor -- percussion, speech, anything
	    clipped -- this under-reads by that material's crest factor;
	  * a transient shorter than Resolume's 43 ms block is already averaged
	    into it before the plugin sees anything.

	The **ballistics** are the standard's, exactly, on either input, and that
	is what the harness checks. The **detector** on this path is not. On a
	capture device it is a real one, with its own stated limit (Vfd.h).
*/
namespace needle::audio
{

/// The number of bins the host is told to fill. Resolume's own figure.
inline constexpr int kBins = 64;

/// One amplitude out of one spectrum: the RMS over the bins, on the FFGL SDK's
/// footing, where every bin at 1.0 reads 1.0 (see "The level", above).
///
/// `power` selects the Bin Law: when the host sends magnitudes the result is
/// `sqrt( sum b^2 / n )`, and when it sends power it is `sqrt( sum b / n )`.
/// Both are the same quantity -- the root of the mean power per bin -- read
/// through the right assumption about what arrived.
float LevelFromSpectrum( const float* bins, int count, bool power );

} // namespace needle::audio
