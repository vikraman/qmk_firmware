#pragma once

// expands a snippet, '@' marks where the cursor ends up
void leader_snip(void *data);

// wraps cursor in \begin{name}/\end{name}
void leader_tex_env(void *data);

// same, seeded with a first \item
void leader_tex_list(void *data);
