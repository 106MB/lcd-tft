#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "st7789.h"

uint8_t palette[256];
uint8_t plasma[ST7789_HEIGHT][ST7789_WIDTH];
uint8_t buffer[ST7789_HEIGHT][ST7789_WIDTH];

struct ColorHSV {
	uint8_t h;
	uint8_t s;
	uint8_t v;

};

// Convert HSV to RGB
uint8_t HSVtoRGB(struct ColorHSV *colorHSV) {
	float r, g, b, h, s, v; // this function works with floats between 0 and 1
	r = 0;
	g = 0;
	b = 0;
	h = colorHSV->h / 256.0f;
	s = colorHSV->s / 256.0f;
	v = colorHSV->v / 256.0f;

	// If saturation is 0, the color is a shade of gray
	if (s == 0) r = g = b = v;

	// If saturation > 0 more complex calculations are needed
	else {
		float f, p, q, t;
		uint32_t i;
		h *= 6; // to bring hue to a number between 0 and 6, better for the calculations
		i = (uint16_t)(floor(h));
		f = h - (float)i; // the fractional part of h
		p = v * (1 - s);
		q = v * (1 - (s * f));
		t = v * (1 - (s * (1 - f)));

		switch(i) {
			case 0:
				r = v; g = t; b = p; break;
			case 1:
				r = q; g = v; b = p; break;
			case 2:
				r = p; g = v; b = t; break;
			case 3:	
				r = p; g = q; b = v; break;
			case 4:
				r = t; g = p; b = v; break;
			case 5:
				r = v; g = p; b = q; break;
		}


	}
	// Convert RGB values to RGB565 
	r *= 32.0f;
	b *= 64.0f;
	g *= 32.0f;

	// Encode rgb values into 16-bit representation
	uint8_t color = 0;
	color |= ((uint8_t) (128.0f + 128.0f * sinf(3.1415f * (float)r / 32.0f))) << 11;
	color |= ((uint8_t) (128.0f + 128.0f * sinf(3.1415f * (float)g / 64.0f))) << 5;
	color |= ((uint8_t) (128.0f + 128.0f * sinf(3.1415f * (float)b / 128.0f)));
	return color;

}

// Generate initial plasma. Place into global plasma buffer
void generate_plasma(void){
	// Generate Palette
	for (uint32_t x = 0; x < 256; x++) {
		struct ColorHSV colorHSV = {(uint8_t)x, 255, 255};
		palette[x] = HSVtoRGB(&colorHSV);
	}

	// generate the plasma once
	for (uint32_t y = 0; y < ST7789_HEIGHT; y++){
		for (uint32_t x = 0; x < ST7789_WIDTH; x++){
			uint8_t color = (uint8_t)((
					128.0f + (128.0f * sinf((float) x / 32.0f))
					+ 128.0f + (128.0f * sinf((float) y / 32.0f))
					) / 2.0f);
				plasma[y][x] = color;
		}
	}

}

// Shift colors of generated palette using current systick count
void animate_plasma(uint16_t palette_shift){

	st7789_set_address_window(0, 0, (ST7789_WIDTH - 1), (ST7789_HEIGHT - 1));

	for (uint32_t y = 0; y < ST7789_HEIGHT; y++){
		for (uint32_t x = 0; x < ST7789_WIDTH; x++){
			buffer[y][x] = palette[(plasma[y][x] + palette_shift) % 256];
			uint8_t pixel[] = {(uint8_t)(buffer[y][x]), (uint8_t)(buffer[y][x])};
			st7789_send_data(pixel, sizeof(pixel));
				}
			}
	
}

#endif // GRAPHICS_H
