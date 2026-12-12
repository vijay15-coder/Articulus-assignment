# Testing Report

| Test | Expected Result | Status |
| :--- | :--- | :--- |
| Application startup | 400 gray points appear evenly spaced | Pending local VS build |
| Circle drag (Problem 1) | Preview circle updates smoothly with mouse | Pending local VS build |
| Circle rasterization (Problem 1) | Nearest points turn blue; thick blue original + thin red inner/outer circles | Pending local VS build |
| Problem 1 reset | New drag resets grid to gray and clears old circles | Pending local VS build |
| Point selection (Problem 2) | Clicking toggles point between gray and blue | Pending local VS build |
| Best-fit circle (`G`) | Least-squares circle displayed through selected points | Pending local VS build |
| Clear command (`C`) | Grid resets to gray and fitted circle disappears | Pending local VS build |
| Invalid input (`<3` pts / collinear) | No crash; console reports descriptive message | Pending local VS build |
