#if !defined(SKELETON_API)
	#define SKELETON_API /* NOTHING */

	#if defined(WIN32) || defined(WIN64)
		#undef SKELETON_API
		#if defined(skeleton_EXPORTS)
			#define SKELETON_API __declspec(dllexport)
		#else
			#define SKELETON_API __declspec(dllimport)
		#endif
	#endif // defined(WIN32) || defined(WIN64)

#endif // !defined(SKELETON_API)

