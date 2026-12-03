piserver (WIP)

My own little file server, written in C, running on a Raspberry Pi.

Little snippet of what it will look like:
dacoi push photo.jpg    # send a file to the Pi
dacoi push -r photo.jpg # same, but replace the existing one (if one with the same name exists)
dacoi pull photo.jpg    # get it back
dacoi ls                # see what's stored
dacoi rm photo.jpg      # delete it

Building: (requires gcc and make)
make       # builds build/dacoi
make clean # wipes the build folder