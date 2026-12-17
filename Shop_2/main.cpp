#ifdef _WIN32
extern "C" __declspec(dllimport) int shop_gui_run();
#else
extern "C" int shop_gui_run();
#endif

int main()
{
	return shop_gui_run();
}
