/*
Copyright (C) 2026 The Community Kingpin contributors

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.
*/
/*
 * example_second_main.c: the engine part of the example's second module: a "downstream:" line for each call, for the
 * tests of the order between modules. It leaves out RendererLoaded and MapRegistering (a member may be NULL). It
 * registers a frame event and does not remove it at Shutdown, which upstream does; the first module, shut down after
 * this one, prints what the events then have.
 */
#include "qcommon/qcommon.h"
#include "qcommon/kpmodule.h"
#include "client/kpframe.h"

#ifdef KP_HAVE_FRAME_EVENTS
// does nothing: the test looks at the registration
static void EXAMPLE_SecondHudDrawing (void *user, const kpframe_t *frame)
{
}

static const kpframeevents_t	EXAMPLE_SecondFrameEvents = { KPFRAMEEVENTS_INIT, .HudDrawing = EXAMPLE_SecondHudDrawing };
#endif

static void EXAMPLE_SecondStartup (void)
{
	Com_Printf ("downstream: example_second startup\n");
#ifdef KP_HAVE_FRAME_EVENTS
	KP_FrameEventsAdd (&EXAMPLE_SecondFrameEvents, NULL);
#endif
}

static void EXAMPLE_SecondShutdown (void)
{
	Com_Printf ("downstream: example_second shutdown\n");
#ifdef KP_HAVE_FRAME_EVENTS
	// both registrations are here: this module's HudDrawing and the first module's FrameDrawn
	Com_Printf ("downstream frame: example_second sees FrameDrawn %i HudDrawing %i\n", KP_FrameEventsHas (KP_FRAMEDRAWN),
		KP_FrameEventsHas (KP_HUDDRAWING_BEFORESTATUS));
#endif
}

static void EXAMPLE_SecondGameFolderChanged (void)
{
	Com_Printf ("downstream: example_second gamefolder\n");
}

const kpmodule_t	EXAMPLE_SecondEngineModule = {
	KPMODULE_INIT,
	.Startup = EXAMPLE_SecondStartup,
	.Shutdown = EXAMPLE_SecondShutdown,
	.GameFolderChanged = EXAMPLE_SecondGameFolderChanged,
};
