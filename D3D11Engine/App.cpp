#include "App.h"

App::App() : wnd(std::make_unique<Window>(800, 600, L"Stupid bullshit"))
{
}

int App::Go()
{
	while (true)
	{
		// process all messages pending, but to not block for new messages
		if (const auto ecode = Window::ProcessMessages())
		{
			// if return optional has value, means we're quitting so return exit code
			return *ecode;
		}

		DoFrame();
	}
}

void App::DoFrame()
{
	if (GetAsyncKeyState('W') & 0x8000)
	{
		wnd->Gfx().ZoomCamera(-0.1f);
	}
	if (GetAsyncKeyState('S') & 0x8000)
	{
		wnd->Gfx().ZoomCamera(0.1f);
	}
	if (GetAsyncKeyState('A') & 0x8000) {
		wnd->Gfx().RotateCamera(0.0f, -0.01f);
	}
	if (GetAsyncKeyState('D') & 0x8000) {
		wnd->Gfx().RotateCamera(0.0f, 0.01f);
	}

	wnd->Gfx().ClearBuffer(0, 0, 256);
	wnd->Gfx().DrawTestTriangle(100, 0.1, 0.05); 
	wnd->Gfx().EndFrame();
}
