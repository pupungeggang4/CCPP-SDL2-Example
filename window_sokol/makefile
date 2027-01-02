LDFLAGS := -ldl -lm

sokol:
	git clone --depth 1 --filter=blob:none --sparse https://github.com/floooh/sokol sokol && \
	git -C sokol sparse-checkout set --no-cone '*.h'

linux-glcore:
	gcc main.c -o main.out -Isokol $(shell sdl2-config --cflags --libs) $(LDFLAGS) -lGL -DSOKOL_GLCORE

linux-gles:
	gcc main.c -o main.out -Isokol $(shell sdl2-config --cflags --libs) $(LDFLAGS) -lGLESv2 -DSOKOL_GLES3

dummy:

