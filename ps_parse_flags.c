#include "push_swap.h"

static int	same_str(const char *a, const char *b)
{
	int	i;

	i = 0;
	while (a[i] && a[i] == b[i])
		i++;
	return (a[i] == b[i]);
}

static int	set_strategy(t_config *cfg, t_strategy strategy)
{
	if (cfg->strategy != STRAT_NONE)
		return (0);
	cfg->strategy = strategy;
	return (1);
}

static int	apply_flag(t_config *cfg, const char *arg)
{
	if (same_str(arg, "--bench"))
	{
		cfg->bench = 1;
		return (1);
	}
	if (same_str(arg, "--simple"))
		return (set_strategy(cfg, STRAT_SIMPLE));
	if (same_str(arg, "--medium"))
		return (set_strategy(cfg, STRAT_MEDIUM));
	if (same_str(arg, "--complex"))
		return (set_strategy(cfg, STRAT_COMPLEX));
	if (same_str(arg, "--adaptive"))
		return (set_strategy(cfg, STRAT_ADAPTIVE));
	return (0);
}

int	parse_flags(int argc, char **argv, t_config *cfg)
{
	int	i;

	cfg->strategy = STRAT_NONE;
	cfg->bench = 0;
	i = 1;
	while (i < argc && argv[i][0] == '-' && argv[i][1] == '-')
	{
		if (!apply_flag(cfg, argv[i]))
			return (-1);
		i++;
	}
	if (cfg->strategy == STRAT_NONE)
		cfg->strategy = STRAT_ADAPTIVE;
	return (i);
}
