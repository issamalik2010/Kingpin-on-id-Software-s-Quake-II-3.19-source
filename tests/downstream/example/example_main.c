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
 * example_main.c: the engine part of the example module. Each call prints a "downstream:" line, which the tests read
 * for the order of the calls. At start-up it registers two console variables and a command; the second variable
 * announces the module to servers in the userinfo. It also registers a frame event and does not remove it at Shutdown,
 * where upstream removes it; the event's SceneAssembled reads the scene's entries, so that the build shows the calls
 * compile and link for a module.
 */
#include "qcommon/qcommon.h"
#include "qcommon/kpmodule.h"
#include "client/kpframe.h"

static void EXAMPLE_Hello_f (void)
{
	// any server can send "example_hello": it only prints
	Com_Printf ("downstream: example hello\n");
}

#ifdef KP_HAVE_FRAME_EVENTS
// does nothing: the test looks at the registration, which upstream removes after the module's Shutdown call
static void EXAMPLE_FrameDrawn (void *user, const kpframe_t *frame)
{
}

// reads the scene's entries and changes none: the server entities in it, counted
static int	EXAMPLE_ServerEntities;

static void EXAMPLE_SceneAssembled (void *user, const kpframe_t *frame)
{
	int		i, n = KP_SceneEntityCount ();

	EXAMPLE_ServerEntities = 0;
	for (i = 0; i < n; i++)
	{
		kpsceneentity_t	info = { KPSCENEENTITY_INIT };

		if (KP_SceneEntity (i, &info) && info.kind == KP_SCENE_SERVER && !info.hidden)
			EXAMPLE_ServerEntities++;
	}
	KP_SceneEntityHide (-1);	// no such entry: ignored
}

static const kpframeevents_t	EXAMPLE_FrameEvents = { KPFRAMEEVENTS_INIT, .SceneAssembled = EXAMPLE_SceneAssembled,
	.FrameDrawn = EXAMPLE_FrameDrawn };
#endif

static void EXAMPLE_Startup (void)
{
	Com_Printf ("downstream: example startup\n");
	Cvar_Get ("example_greeting", "1", CVAR_ARCHIVE);
	Cvar_Get ("example_ver", "0.1", CVAR_USERINFO | CVAR_NOSET);
	Cmd_AddCommand ("example_hello", EXAMPLE_Hello_f);
#ifdef KP_HAVE_FRAME_EVENTS
	KP_FrameEventsAdd (&EXAMPLE_FrameEvents, NULL);
#endif
}

static void EXAMPLE_Shutdown (void)
{
	Com_Printf ("downstream: example shutdown\n");
	Cmd_RemoveCommand ("example_hello");
}

static void EXAMPLE_RendererLoaded (void)
{
	Com_Printf ("downstream: example renderer\n");
}

static void EXAMPLE_GameFolderChanged (void)
{
	Com_Printf ("downstream: example gamefolder\n");
}

static void EXAMPLE_MapRegistering (void)
{
	Com_Printf ("downstream: example mapregistering\n");
}

const kpmodule_t	EXAMPLE_EngineModule = {
	KPMODULE_INIT,
	.Startup = EXAMPLE_Startup,
	.Shutdown = EXAMPLE_Shutdown,
	.RendererLoaded = EXAMPLE_RendererLoaded,
	.GameFolderChanged = EXAMPLE_GameFolderChanged,
	.MapRegistering = EXAMPLE_MapRegistering,
};
