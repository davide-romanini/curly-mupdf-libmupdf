package com.artifex.mupdf.fitz;

import java.net.URL;

public class CurlInputStream extends FitzSeekableInputStream {

	private CurlInputStream(long fzStream) {
		super(fzStream);
	}

	public static CurlInputStream fromURL(URL url) {
		return fromURL(url, null);
	}

	public static CurlInputStream fromURL(URL url, ProgressCallback cb) {
		long fzStream = openUrl(url.toString(), cb);
		return new CurlInputStream(fzStream);
	}

	private native static long openUrl(String string, ProgressCallback cb);
}
