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

#ifdef HAVE_LIBWEBP
#include "mupdf/fitz.h"

#include "pixmap-imp.h"

#include "webp/decode.h"

fz_pixmap *
fz_load_webp(fz_context *ctx, const unsigned char *p, size_t total)
{

    fz_pixmap *image = NULL;
    int width, height;
    fz_colorspace *cs;

    uint8_t *decoded = WebPDecodeRGB(p, total, &width, &height);
    if(decoded == NULL) fz_throw(ctx, FZ_ERROR_FORMAT, "cannot decode webp data");

    size_t stride = ((size_t) width * 3 * 8 + 7) / 8;
    cs = fz_keep_colorspace(ctx, fz_device_rgb(ctx));

    fz_var(image);
	fz_try(ctx)
	{
        image = fz_new_pixmap(ctx, cs, width, height, NULL, 0);
        fz_unpack_tile(ctx, image, decoded, 3, 8, stride, 0);
        fz_set_pixmap_resolution(ctx, image, 96, 96);
    }
    fz_always(ctx)
	{
        fz_drop_colorspace(ctx, cs);
        WebPFree(decoded);
	}
	fz_catch(ctx)
	{
		fz_drop_pixmap(ctx, image);
		fz_rethrow(ctx);
	}

    return image;
}

void
fz_load_webp_info(fz_context *ctx, const unsigned char *p, size_t total, int *wp, int *hp, int *xresp, int *yresp, fz_colorspace **cspacep)
{

    int width, height;
    int result = WebPGetInfo(p, total, &width, &height);
    if(!result) fz_throw(ctx, FZ_ERROR_FORMAT, "cannot get webp info");

    *wp = width;
    *hp = height;
    *cspacep = fz_keep_colorspace(ctx, fz_device_rgb(ctx));
    *xresp = 96;
    *yresp = 96;
}
#endif
