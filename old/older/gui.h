/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#ifndef INC__FIBRATION_GUI_H
#define INC__FIBRATION_GUI_H

#include <SDL2/SDL.h>
#include <uni/types/int.h>

/*
 * The idea here is that we can organize the gui as an array of boxes. When
 * SDL events are received, we decide which box they go to. Events are sent to
 * whichever box has been most recently interacted with, with some events such
 * as mouse clicks which are able to change which box is active.
 *
 * Each box has x, y, h, w, and layer variables, which define a bounding box.
 * Mouse clicks within the bounding box cause a box to become active. Conflicts
 * from overlapping boxes are decided based on layer. Boxes where visible=0 are
 * not considered and cannot become active unless the visibility variable
 * becomes nonzero.
 *
 * SDL events are passed onto all gui objects with a tag that matches the tag
 * on the active gui_box.
 *
 * There might need to be some caveats added to this, but this is a good model
 * to start with.
 */
struct gui_box
{
	s32 x, y, h, w, tag;
	u8 layer, visible;
};


struct gui_scrollbar
{
	s32					tag;
};


struct gui_array
{
	struct gui_box*		boxes;
	s32					boxct, active;
};

#endif /* INC__FIBRATION_GUI_H */
