#ifndef TIME_HPP
#define TIME_HPP

struct Time
{
	//public set
	u32 fps = DEFAULT_FPS;					// desired frames per second
	float time_scale = 1.f;					// time scale of the app
	bool is_controlled_frame_rate = true;	// cap frame rate

private:
	float m_delta_time = 0.f;			// frame_time * time_scale
	double m_frame_rate = 0.0;			// application's frame rate
	double m_frame_time = 0.0;			// times took the last frame
	double m_frame_start_time = 0.0;	// time at the start of the frame
	double m_time_count = 0.0;			// time since launch
	u64 m_frame_count = 0;				// frames since launch

public:
	void reset();			// reset every time data (except settable variables)
	void start_frame();
	void end_frame();

	// gettors 
	const float & delta_time = m_delta_time;
	const double & frame_rate = m_frame_rate;
	const double & frame_time = m_frame_time;
	const double & time_count = m_time_count;
	const u64 & frame_count = m_frame_count;	// (is this good practice?)

};

// Frame Rate Controller
extern Time frc;		// TODO: make singleton

#endif
