#pragma once

#include <string>

#include "Vfd.h"

#include <FFGLSDK.h>

namespace needle::vfd
{
/**
	The VFD's draw: its own program, one triangle, into the host's FBO.
	Compiled the first time a VFD frame is drawn, never in InitGL, so a host
	that never selects the VFD never compiles it. The host's GL state is put
	back as it was found (needle::SavedGlState, Render.h).
*/
class Renderer
{
public:
	bool Ensure();///< compile on first use; false (with Note()) if it cannot
	void DeInitGL();
	bool Ready() const { return mReady; }
	void Draw( const Picture& pic, GLuint hostFBO );
	/// Straight alpha (false, every FFGL host) or premultiplied (the browser
	/// demo's canvas). See NeedlePlugin::SetPremultipliedOutput.
	void SetPremultiplied( bool premultiplied ) { mPremultiplied = premultiplied; }
	const std::string& Note() const { return mNote; }

private:
	ffglex::FFGLShader mProgram;
	GLuint             mVao   = 0;
	bool               mReady = false;
	bool               mTried = false;
	bool               mPremultiplied = false;
	std::string        mNote;
};
} // namespace needle::vfd
