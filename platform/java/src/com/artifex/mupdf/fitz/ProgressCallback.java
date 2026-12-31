package com.artifex.mupdf.fitz;

public interface ProgressCallback {
	void onProgress(boolean complete, int progress);
}
