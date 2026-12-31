package com.artifex.mupdf.fitz;

import java.io.IOException;

public class FitzSeekableInputStream extends FitzInputStream implements SeekableInputStream {
	FitzSeekableInputStream(long p) {
		super(p);
	}

	@Override
	public native long seek(long offset, int whence) throws IOException;

	@Override
	public native long position() throws IOException;
}
