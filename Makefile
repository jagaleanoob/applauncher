CFLAGS = -I./include ${shell pkg-config --cflags gtk4} -I/usr/include/gtk4-layer-shell
LIBS = ${shell pkg-config --libs gtk4} -lgtk4-layer-shell

SOURCES = src/main.c src/app.c src/search.c src/ui.c
OBJECTS = $(SOURCES:.c=.o)

applauncher: $(OBJECTS)
	gcc $(CFLAGS) -o applauncher $(OBJECTS) $(LIBS)

%.o: %.c
	gcc $(CFLAGS) -c $< -o $@

clean:
	rm -f applauncher $(OBJECTS)
