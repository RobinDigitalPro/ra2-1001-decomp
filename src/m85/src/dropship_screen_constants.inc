/*
 * The cameo grid the player picks units from. It is two columns of four,
 * each cameo separated from the next by the gap values.
 */
DROPSHIP_CONSTANT(int, _cameo_count, 8)
DROPSHIP_CONSTANT(int, _cameo_x, 491)
DROPSHIP_CONSTANT(int, _cameo_y, 25)
DROPSHIP_CONSTANT(int, _cameo_width, 64)
DROPSHIP_CONSTANT(int, _cameo_height, 48)
DROPSHIP_CONSTANT(int, _cameo_gap_x, 4)
DROPSHIP_CONSTANT(int, _cameo_gap_y, 2)

/*
 * The two buttons that scroll the cameo grid, and the places they occupy
 * in the button array.
 */
DROPSHIP_CONSTANT(int, _up_x, 527)
DROPSHIP_CONSTANT(int, _up_y, 229)
DROPSHIP_CONSTANT(int, _down_x, 557)
DROPSHIP_CONSTANT(int, _down_y, 229)
DROPSHIP_CONSTANT(int, _up_index, 8)
DROPSHIP_CONSTANT(int, _down_index, 9)

/*
 * The loadout slots the chosen units are shown in. They follow the scroll
 * buttons in the button array, and wrap onto a second row after two of them.
 */
DROPSHIP_CONSTANT(int, _slot_index, 10)
DROPSHIP_CONSTANT(int, _slot_width, 64)
DROPSHIP_CONSTANT(int, _slot_gap_x, 2)
DROPSHIP_CONSTANT(int, _slot_x, 53)
DROPSHIP_CONSTANT(int, _slot_height, 48)

/*
 * Units cheaper than this are never offered.
 */
DROPSHIP_CONSTANT(int, _minimum_cost, 10)

/*
 * The green lights that flash beside the dropship as it is loaded.
 */
DROPSHIP_CONSTANT(int, _light_rate, 100)
DROPSHIP_CONSTANT(int, _light_x, 371)

/*
 * A cameo that has just been used up fades between the two alpha levels at
 * this rate.
 */
DROPSHIP_CONSTANT(int, _fade_rate, 10)
DROPSHIP_CONSTANT(int, _fade_low, 63)
DROPSHIP_CONSTANT(int, _fade_scale, 70)

/*
 * The looping animation printed down the left of the screen.
 */
DROPSHIP_CONSTANT(int, _loadout_rate, 250)
DROPSHIP_CONSTANT(int, _loadout_x, 45)
DROPSHIP_CONSTANT(int, _loadout_y, 0)

/*
 * How quickly a cameo dissolves into the slot it was dropped into.
 */
DROPSHIP_CONSTANT(int, _dissolve_scale, 30)
DROPSHIP_CONSTANT(int, _dissolve_rate, 7)

/*
 * The credits readout, and how often it is allowed to count toward the
 * amount the player has left.
 */
DROPSHIP_CONSTANT(int, _money_x, 500)
DROPSHIP_CONSTANT(int, _money_y, 385)
DROPSHIP_CONSTANT(int, _money_rate, 50)

/*
 * A button stays "clicked" for this long, so that holding the mouse down
 * does not load the dropship in one go.
 */
DROPSHIP_CONSTANT(int, _click_delay, 300)

/*
 * A third button width, which nothing reads: every rect that could have
 * spent it folds to the same bytes the cameo width gives.
 */
DROPSHIP_CONSTANT(int, _button_width, 64)

/*
 * The light that blinks in the cockpit. It is stepped at this rate once it
 * starts, and it only starts on the rare frame that the chance comes up.
 */
DROPSHIP_CONSTANT(int, _pilot_rate, 150)
DROPSHIP_CONSTANT(float, _pilot_chance, 0.02f)
DROPSHIP_CONSTANT(int, _pilot_x, 284)
DROPSHIP_CONSTANT(int, _pilot_y, 151)
DROPSHIP_CONSTANT(int, _pilot_delay, 5)
