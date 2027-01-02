#define SOKOL_IMPL
#include <SDL2/SDL.h>
#include <sokol_gfx.h>
#include <sokol_log.h>
#include <stdio.h>
#include <stdlib.h>

void read_file_to_buf(const char* path, char* buf, int size) {
	FILE *fp = fopen(path, "rb");
	if (!fp) {
		buf[0] = 0; return;
	} else {
		int len = fread(buf, 1, size, fp);
		buf[len] = 0;
		fclose(fp);
		return;
	}
}

static sg_swapchain get_sdl_swapchain(SDL_Window* win) {
	int w = 0, h = 0;
	SDL_GL_GetDrawableSize(win, &w, &h);
	return (sg_swapchain) {
		.width = w,
		.height = h,
		.sample_count = 1,
		.color_format = SG_PIXELFORMAT_RGBA8,
		.depth_format = SG_PIXELFORMAT_DEPTH,
		.gl.framebuffer = 0,
	};
}

int main(int argc, char** argv) {
	// SDL Setup
	SDL_Init(SDL_INIT_VIDEO);
	#ifdef __APPLE__
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
	#endif
	#if defined(SOKOL_GLCORE)
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
	#elif defined(SOKOL_GLES3)
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
	#endif
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

	SDL_Window* window = SDL_CreateWindow(
		"SDL2 + Sokol", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600,
		SDL_WINDOW_OPENGL | SDL_WINDOW_ALLOW_HIGHDPI
	);
	SDL_GLContext ctx = SDL_GL_CreateContext(window);
	SDL_GL_MakeCurrent(window, ctx);

	// Sokol Setup
	sg_setup(&(sg_desc) {
		.environment.defaults = {
			.color_format = SG_PIXELFORMAT_RGBA8,
			.depth_format = SG_PIXELFORMAT_DEPTH,
			.sample_count = 1,
		},
		.logger.func = slog_func,
	});

	char vsbuf[2048], fsbuf[2048];
	#if defined(SOKOL_GLCORE)
	read_file_to_buf("shader/core.vert", vsbuf, 2048);
	read_file_to_buf("shader/core.frag", fsbuf, 2048);
	#elif defined(SOKOL_GLES3)
	read_file_to_buf("shader/es.vert", vsbuf, 2048);
	read_file_to_buf("shader/es.frag", fsbuf, 2048);
	#endif
	sg_shader shd = sg_make_shader(&(sg_shader_desc){
		.vertex_func.source = vsbuf,
		.fragment_func.source = fsbuf,
	});

	const float vertices[] = {
		0.0f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		-0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
		0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f
	};

	sg_buffer vbuf = sg_make_buffer(&(sg_buffer_desc) {.data = SG_RANGE(vertices)});
	sg_pipeline pip = sg_make_pipeline(&(sg_pipeline_desc) {
		.shader = shd,
		.layout = {
			.attrs = {
				[0].format = SG_VERTEXFORMAT_FLOAT3,
				[1].format = SG_VERTEXFORMAT_FLOAT4
			},
		},
	});
	sg_bindings bind = {
		.vertex_buffers = {vbuf},
	};

	int running = 1;
	while (running) {
		SDL_Event e;
		while (SDL_PollEvent(&e)) {
			if (e.type ==SDL_QUIT) {
				running = 0;
			}
		}

		sg_begin_pass(&(sg_pass) {
			.action.colors[0] = {
				.load_action = SG_LOADACTION_CLEAR,
				.clear_value = {0.1f, 0.1f, 0.1f, 1.0f},
			},
			.swapchain = get_sdl_swapchain(window),
		});

		sg_apply_pipeline(pip);
		sg_apply_bindings(&bind);
		sg_draw(0, 3, 1);
		sg_end_pass();
		sg_commit();
		SDL_GL_SwapWindow(window);
	}
	sg_shutdown();
	SDL_GL_DeleteContext(ctx);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}
