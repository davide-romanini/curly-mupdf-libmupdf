// Copyright (C) 2004-2021 Artifex Software, Inc.
//
// This file is part of MuPDF.
//
// MuPDF is free software: you can redistribute it and/or modify it under the
// terms of the GNU Affero General Public License as published by the Free
// Software Foundation, either version 3 of the License, or (at your option)
// any later version.
//
// MuPDF is distributed in the hope that it will be useful, but WITHOUT ANY
// WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for more
// details.
//
// You should have received a copy of the GNU Affero General Public License
// along with MuPDF. If not, see <https://www.gnu.org/licenses/agpl-3.0.en.html>
//
// Alternative licensing terms are available from the licensor.
// For commercial licensing, see <https://www.artifex.com/> or contact
// Artifex Software, Inc., 39 Mesa Street, Suite 108A, San Francisco,
// CA 94129, USA, for further information.

/* FitzInputStream interface */

JNIEXPORT jboolean JNICALL
FUN(FitzInputStream_markSupported)(JNIEnv *env, jobject self)
{
	fz_context *ctx = get_context(env);
	fz_stream *stm = from_FitzInputStream_safe(env, self);
	jboolean closed = JNI_TRUE;

	if (!ctx || !stm) return JNI_FALSE;

	closed = (*env)->GetBooleanField(env, self, fid_FitzInputStream_closed);
	if (closed) jni_throw_uoe(env, "stream closed");

	return stm->seek != NULL;
}

JNIEXPORT void JNICALL
FUN(FitzInputStream_mark)(JNIEnv *env, jobject self, jint readlimit)
{
	fz_context *ctx = get_context(env);
	fz_stream *stm = from_FitzInputStream_safe(env, self);
	jlong markpos = 0;
	jboolean closed = JNI_TRUE;

	if (!ctx || !stm) return;
	if (stm->seek == NULL) jni_throw_uoe_void(env, "mark not supported");

	closed = (*env)->GetBooleanField(env, self, fid_FitzInputStream_closed);
	if (closed) jni_throw_uoe_void(env, "stream closed");

	fz_try(ctx)
		markpos = fz_tell(ctx, stm);
	fz_catch(ctx)
		jni_rethrow_void(env, ctx);

	(*env)->SetLongField(env, self, fid_FitzInputStream_markpos, markpos);
}

JNIEXPORT void JNICALL
FUN(FitzInputStream_reset)(JNIEnv *env, jobject self)
{
	fz_context *ctx = get_context(env);
	fz_stream *stm = from_FitzInputStream_safe(env, self);
	jboolean closed = JNI_TRUE;
	jlong markpos = -1;

	if (!ctx || !stm) return;

	if (stm->seek == NULL) jni_throw_uoe_void(env, "reset not supported");
	closed = (*env)->GetBooleanField(env, self, fid_FitzInputStream_closed);
	if (closed) jni_throw_uoe_void(env, "stream closed");

	markpos = (*env)->GetLongField(env, self, fid_FitzInputStream_markpos);
	if (markpos < 0) jni_throw_io_void(env, "mark not set");

	fz_try(ctx)
		fz_seek(ctx, stm, markpos, SEEK_SET);
	fz_catch(ctx)
		jni_rethrow_void(env, ctx);
}

JNIEXPORT jint JNICALL
FUN(FitzInputStream_available)(JNIEnv *env, jobject self)
{
	fz_context *ctx = get_context(env);
	fz_stream *stm = from_FitzInputStream_safe(env, self);
	jint available = 0;
	jboolean closed = JNI_TRUE;

	if (!ctx || !stm) return -1;

	closed = (*env)->GetBooleanField(env, self, fid_FitzInputStream_closed);
	if (closed) jni_throw_uoe(env, "stream closed");

	fz_try(ctx)
		available = fz_available(ctx, stm, 1);
	fz_catch(ctx)
		jni_rethrow(env, ctx);

	return available;
}

JNIEXPORT jint JNICALL
FUN(FitzInputStream_readByte)(JNIEnv *env, jobject self)
{
	fz_context *ctx = get_context(env);
	fz_stream *stm = from_FitzInputStream_safe(env, self);
	jboolean closed = JNI_TRUE;
	jbyte b = 0;

	if (!ctx || !stm) return -1;

	closed = (*env)->GetBooleanField(env, self, fid_FitzInputStream_closed);
	if (closed) jni_throw_uoe(env, "stream closed");

	fz_try(ctx)
		b = fz_read_byte(ctx, stm);
	fz_catch(ctx)
		jni_rethrow(env, ctx);

	return b;
}

JNIEXPORT jint JNICALL
FUN(FitzInputStream_readArray)(JNIEnv *env, jobject self, jobject jarr, jint off, jint len)
{
	fz_context *ctx = get_context(env);
	fz_stream *stm = from_FitzInputStream_safe(env, self);
	jboolean closed = JNI_TRUE;
	jbyte *arr = NULL;
	jint n = 0;

    if (stm->eof) return EOF;

	if (!ctx || !stm) return -1;
	if (!jarr) jni_throw_arg(env, "buffer must not be null");

	closed = (*env)->GetBooleanField(env, self, fid_FitzInputStream_closed);
	if (closed) jni_throw_uoe(env, "stream closed");

	arr = (*env)->GetByteArrayElements(env, jarr, NULL);
	if (!arr) jni_throw_arg(env, "cannot get buffer to read into");

	fz_try(ctx)
		n = fz_read(ctx, stm, (unsigned char *) arr + off, len);
	fz_always(ctx)
		(*env)->ReleaseByteArrayElements(env, jarr, arr, 0);
	fz_catch(ctx)
		jni_rethrow(env, ctx);

	return n;
}

JNIEXPORT void JNICALL
FUN(FitzInputStream_finalize)(JNIEnv *env, jobject self)
{
	fz_context *ctx = get_context(env);
	fz_stream *stm = from_FitzInputStream_safe(env, self);
	if (!ctx || !stm) return;
	(*env)->SetLongField(env, self, fid_FitzInputStream_pointer, 0);
	fz_drop_stream(ctx, stm);
}

JNIEXPORT void JNICALL
FUN(FitzInputStream_close)(JNIEnv *env, jobject self)
{
	fz_context *ctx = get_context(env);
	fz_stream *stm = from_FitzInputStream_safe(env, self);
	jboolean closed = JNI_TRUE;

	if (!ctx || !stm) return;

	closed = (*env)->GetBooleanField(env, self, fid_FitzInputStream_closed);
	if (closed) jni_throw_uoe_void(env, "stream closed");

	(*env)->SetBooleanField(env, self, fid_FitzInputStream_closed, JNI_TRUE);
}

JNIEXPORT jlong JNICALL
FUN(FitzSeekableInputStream_position)(JNIEnv *env, jobject self) {
    fz_context *ctx = get_context(env);
    fz_stream *stm = from_FitzInputStream_safe(env, self);
    jlong position = 0;
    jboolean closed = JNI_TRUE;

    if (!ctx || !stm) return -1;
    if (stm->seek == NULL) jni_throw_uoe(env, "position not supported");

    closed = (*env)->GetBooleanField(env, self, fid_FitzInputStream_closed);
    if (closed) jni_throw_uoe(env, "stream closed");

    fz_try(ctx)
        position = fz_tell(ctx, stm);
    fz_catch(ctx)
        jni_rethrow(env, ctx);

    return position;
}

JNIEXPORT jlong JNICALL
FUN(FitzSeekableInputStream_seek)(JNIEnv *env, jobject self, jlong offset,
                                                         jint whence) {
    jlong ret = 0;
    fz_context *ctx = get_context(env);
    fz_stream *stm = from_FitzInputStream_safe(env, self);
    jboolean closed = JNI_TRUE;

    if (!ctx || !stm) return -1;
    if (stm->seek == NULL) jni_throw_uoe(env, "seek not supported");

    closed = (*env)->GetBooleanField(env, self, fid_FitzInputStream_closed);
    if (closed) jni_throw_uoe(env, "stream closed");

    fz_try(ctx) {
        fz_seek(ctx, stm, offset, whence);
        ret = fz_tell(ctx, stm);
    }
    fz_catch(ctx)
        jni_rethrow(env, ctx);

    return ret;
}

struct curl_progress_ctx {
    JavaVM *vm;
    jobject cb;
};

void curl_progress_callback(void *user_data, int download_finished_or_stopped, int progress) {
    if(!user_data) return;
    struct curl_progress_ctx *ctx = (struct curl_progress_ctx *) user_data;
    JNIEnv *env;
    jint result = (*ctx->vm)->AttachCurrentThread(ctx->vm, &env, NULL);
    if (result != 0) {
        return;
    }
    (*env)->CallVoidMethod(env, ctx->cb, mid_ProgressCallback_onProgress, (jboolean)download_finished_or_stopped, (jint)progress);
    if((*env)->ExceptionOccurred(env)) {
        (*env)->ExceptionClear(env);
    }
    if(download_finished_or_stopped) {
        // will not be called again
        (*env)->DeleteGlobalRef(env, ctx->cb);
    }
    (*ctx->vm)->DetachCurrentThread(ctx->vm);
    if(download_finished_or_stopped) {
        free(ctx);
    }
}

JNIEXPORT jlong JNICALL
FUN(CurlInputStream_openUrl)(JNIEnv *env, jclass clazz, jstring jurl, jobject cb) {
    extern fz_stream *fz_open_url(fz_context *ctx, const char *url, int kbps,
                                  void (*on_data)(void*,int,int), void *arg);
    fz_stream *ret = NULL;
    fz_context *ctx = get_context(env);
    if(!ctx) return jlong_cast(NULL);

    jint url_length = (*env)->GetStringUTFLength(env, jurl);
    // impose a limit on long urls
    if(url_length > 2048) {
        jni_throw_run(env, "url too long (exceeds 2048 bytes)");
    }

    const char *url = (*env)->GetStringUTFChars(env, jurl, NULL);
    if (!url) jni_throw_run(env, "cannot get characters in url string");

    // url is not necessarily null terminated, copy it on the stack
    char null_terminated_url[url_length + 1];
    memcpy(null_terminated_url, url, url_length);
    null_terminated_url[url_length] = '\0';
    (*env)->ReleaseStringUTFChars(env, jurl, url);

    struct curl_progress_ctx *cb_ctx = NULL;
    if(cb != NULL) {
        cb_ctx = malloc(sizeof(struct curl_progress_ctx));
        if(cb_ctx != NULL) {
            jint result = (*env)->GetJavaVM(env, &cb_ctx->vm);
            if(result != 0) {
                free(cb_ctx);
                cb_ctx = NULL;
            } else {
                cb_ctx->cb = (*env)->NewGlobalRef(env, cb);
            }
        }
    }
    fz_try(ctx)
        ret = fz_open_url(ctx, null_terminated_url, 0, cb_ctx ? curl_progress_callback : NULL, cb_ctx);
    fz_catch(ctx)
        jni_rethrow(env, ctx);

    return jlong_cast(ret);
}
