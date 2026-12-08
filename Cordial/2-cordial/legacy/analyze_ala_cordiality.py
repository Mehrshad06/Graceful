#!/usr/bin/env python3
"""
Analyze Ala(m,G,k) cordiality results.

Input:
    ala_cordial_results(1).txt

The file contains lines such as:
    m=1, n=2, k=1, t=1, G_class=1/1: NOT CORDIAL
    m=1, n=2, k=2, t=1, G_class=1/1: CORDIAL

The script:
1. Parses every result line.
2. Checks the reported totals against the data.
3. Produces multiple charts showing possible relations between
   m, n, k, t and cordiality.

Plots created:
    01_cordial_rate_by_m.png
    02_cordial_rate_by_n.png
    03_cordial_rate_by_k.png
    04_cordial_rate_by_t.png
    05_cordial_rate_m_vs_k.png
    06_cordial_rate_n_vs_t.png
    07_cordial_count_m_vs_k.png
    08_cordial_count_n_vs_t.png
    09_non_cordial_map_n_vs_t.png
    10_non_cordial_map_m_vs_k.png
    11_non_cordial_rate_by_m_n.png
    12_parameter_scatter.png

A combined multi-panel figure is also saved as:
    ala_cordiality_overview.png

Requirements:
    Python 3
    pandas
    matplotlib
    numpy
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

import numpy as np
import pandas as pd
import matplotlib.pyplot as plt


INPUT_FILE = Path("ala_cordial_results.txt")
OUTPUT_DIR = Path("ala_cordial_charts")


LINE_RE = re.compile(
    r"m=(\d+),\s*n=(\d+),\s*k=(\d+),\s*t=(\d+),\s*"
    r"G_class=(\d+)/(\d+):\s*(CORDIAL|NOT CORDIAL)"
)


def parse_results(path: Path) -> pd.DataFrame:
    """Parse all graph-result lines from the text file."""
    if not path.exists():
        raise FileNotFoundError(
            f"Could not find input file: {path}\n"
            f"Put this script in the same directory as the results file, "
            f"or change INPUT_FILE."
        )

    rows = []

    with path.open("r", encoding="utf-8") as f:
        for line_number, line in enumerate(f, start=1):
            match = LINE_RE.search(line)
            if not match:
                continue

            m, n, k, t, g_class, g_total, result = match.groups()

            rows.append(
                {
                    "m": int(m),
                    "n": int(n),
                    "k": int(k),
                    "t": int(t),
                    "G_class": int(g_class),
                    "G_total": int(g_total),
                    "cordial": 1 if result == "CORDIAL" else 0,
                    "status": result,
                }
            )

    if not rows:
        raise ValueError("No cordiality result lines were found in the file.")

    return pd.DataFrame(rows)


def verify_data(df: pd.DataFrame, text: str) -> None:
    """Perform basic consistency checks before plotting."""
    required = {
        "m", "n", "k", "t", "G_class", "G_total", "cordial", "status"
    }
    missing = required - set(df.columns)
    if missing:
        raise ValueError(f"Missing expected columns: {sorted(missing)}")

    if (df["m"] > df["k"]).any():
        raise ValueError("Found an instance violating m <= k.")

    if (df["t"] >= df["n"]).any():
        raise ValueError("Found an instance violating t < n.")

    if not set(df["status"].unique()).issubset({"CORDIAL", "NOT CORDIAL"}):
        raise ValueError("Unexpected cordiality status found.")

    parsed_total = len(df)
    parsed_cordial = int(df["cordial"].sum())
    parsed_non = parsed_total - parsed_cordial

    total_match = re.search(r"TOTAL INSTANCES:\s*(\d+)", text)
    cordial_match = re.search(r"CORDIAL:\s*(\d+)", text)
    non_match = re.search(r"NOT CORDIAL:\s*(\d+)", text)

    if total_match:
        file_total = int(total_match.group(1))
        if file_total != parsed_total:
            raise ValueError(
                f"TOTAL INSTANCES mismatch: file={file_total}, "
                f"parsed={parsed_total}"
            )

    if cordial_match:
        file_cordial = int(cordial_match.group(1))
        if file_cordial != parsed_cordial:
            raise ValueError(
                f"CORDIAL total mismatch: file={file_cordial}, "
                f"parsed={parsed_cordial}"
            )

    if non_match:
        file_non = int(non_match.group(1))
        if file_non != parsed_non:
            raise ValueError(
                f"NOT CORDIAL total mismatch: file={file_non}, "
                f"parsed={parsed_non}"
            )

    print(f"Parsed instances : {parsed_total}")
    print(f"Cordial          : {parsed_cordial}")
    print(f"Not cordial      : {parsed_non}")
    print(f"Cordiality rate  : {parsed_cordial / parsed_total:.4%}")
    print("Data verification: PASSED")


def save_show(fig: plt.Figure, filename: str) -> None:
    path = OUTPUT_DIR / filename
    fig.tight_layout()
    fig.savefig(path, dpi=180, bbox_inches="tight")
    plt.close(fig)
    print(f"Saved: {path}")


def rate_by(df: pd.DataFrame, column: str) -> pd.DataFrame:
    return (
        df.groupby(column)["cordial"]
        .agg(["mean", "sum", "count"])
        .reset_index()
        .rename(columns={"mean": "cordial_rate"})
    )


def plot_marginal_rates(df: pd.DataFrame) -> None:
    for column in ["m", "n", "k", "t"]:
        summary = rate_by(df, column)

        fig, ax = plt.subplots(figsize=(7, 5))
        ax.plot(
            summary[column],
            summary["cordial_rate"] * 100,
            marker="o",
            linewidth=2,
        )
        ax.set_xlabel(column)
        ax.set_ylabel("Cordial instances (%)")
        ax.set_title(f"Cordiality rate versus {column}")
        ax.set_xticks(sorted(summary[column].unique()))
        ax.set_ylim(0, 100)
        ax.grid(alpha=0.25)

        save_show(fig, f"{len(list(OUTPUT_DIR.glob('*')))+1:02d}_cordial_rate_by_{column}.png")


def pivot_heatmap(
    df: pd.DataFrame,
    row: str,
    col: str,
    value: str,
    title: str,
    filename: str,
    percent: bool = True,
) -> None:
    table = (
        df.groupby([row, col])["cordial"]
        .agg(["mean", "sum", "count"])
        .reset_index()
    )

    value_col = "mean" if percent else "sum"
    matrix = table.pivot(index=row, columns=col, values=value_col)

    fig, ax = plt.subplots(figsize=(8, 6))
    data = matrix.to_numpy(dtype=float)

    if percent:
        display_data = data * 100
        cmap_min, cmap_max = 0, 100
    else:
        display_data = data
        cmap_min = 0
        cmap_max = np.nanmax(display_data) if np.isfinite(display_data).any() else 1

    image = ax.imshow(
        display_data,
        origin="lower",
        aspect="auto",
        interpolation="nearest",
        vmin=cmap_min,
        vmax=cmap_max,
    )

    ax.set_xticks(np.arange(len(matrix.columns)))
    ax.set_xticklabels(matrix.columns)
    ax.set_yticks(np.arange(len(matrix.index)))
    ax.set_yticklabels(matrix.index)

    ax.set_xlabel(col)
    ax.set_ylabel(row)
    ax.set_title(title)

    for i in range(display_data.shape[0]):
        for j in range(display_data.shape[1]):
            value_here = display_data[i, j]
            if np.isfinite(value_here):
                text_value = f"{value_here:.1f}%" if percent else f"{int(value_here)}"
                ax.text(j, i, text_value, ha="center", va="center")

    colorbar = fig.colorbar(image, ax=ax)
    colorbar.set_label("Cordiality rate (%)" if percent else "Number cordial")

    save_show(fig, filename)


def plot_non_cordial_map(df: pd.DataFrame, row: str, col: str, filename: str) -> None:
    grouped = (
        df.groupby([row, col])["cordial"]
        .agg(["mean", "count"])
        .reset_index()
    )
    grouped["non_cordial_rate"] = 1.0 - grouped["mean"]

    matrix = grouped.pivot(index=row, columns=col, values="non_cordial_rate")

    fig, ax = plt.subplots(figsize=(8, 6))
    data = matrix.to_numpy(dtype=float) * 100

    image = ax.imshow(
        data,
        origin="lower",
        aspect="auto",
        interpolation="nearest",
        vmin=0,
        vmax=100,
    )

    ax.set_xticks(np.arange(len(matrix.columns)))
    ax.set_xticklabels(matrix.columns)
    ax.set_yticks(np.arange(len(matrix.index)))
    ax.set_yticklabels(matrix.index)
    ax.set_xlabel(col)
    ax.set_ylabel(row)
    ax.set_title(f"Non-cordiality rate: {row} versus {col}")

    for i in range(data.shape[0]):
        for j in range(data.shape[1]):
            value_here = data[i, j]
            if np.isfinite(value_here):
                ax.text(j, i, f"{value_here:.1f}%", ha="center", va="center")

    colorbar = fig.colorbar(image, ax=ax)
    colorbar.set_label("Non-cordial instances (%)")

    save_show(fig, filename)


def plot_parameter_scatter(df: pd.DataFrame) -> None:
    """
    Scatter plot using n on the x-axis and t on the y-axis.
    Marker size represents how many instances share (n,t,m,k),
    and the point value represents cordiality rate.
    """
    grouped = (
        df.groupby(["n", "t"])["cordial"]
        .agg(["mean", "count"])
        .reset_index()
    )

    fig, ax = plt.subplots(figsize=(8, 6))

    sizes = 60 + 18 * grouped["count"].to_numpy()
    values = grouped["mean"].to_numpy() * 100

    scatter = ax.scatter(
        grouped["n"],
        grouped["t"],
        s=sizes,
        c=values,
        cmap="viridis",
        vmin=0,
        vmax=100,
        edgecolors="black",
        linewidths=0.5,
    )

    for _, row in grouped.iterrows():
        ax.annotate(
            f"{row['mean']*100:.0f}%",
            (row["n"], row["t"]),
            xytext=(4, 4),
            textcoords="offset points",
            fontsize=8,
        )

    ax.set_xlabel("n")
    ax.set_ylabel("t")
    ax.set_title("Cordiality rate across (n,t)")
    ax.set_xticks(sorted(df["n"].unique()))
    ax.set_yticks(sorted(df["t"].unique()))
    ax.grid(alpha=0.2)

    colorbar = fig.colorbar(scatter, ax=ax)
    colorbar.set_label("Cordiality rate (%)")

    save_show(fig, "12_parameter_scatter.png")


def plot_overview(df: pd.DataFrame) -> None:
    """Make one compact multi-panel overview figure."""
    fig, axes = plt.subplots(2, 3, figsize=(16, 9))

    parameter_columns = ["m", "n", "k", "t"]

    for ax, column in zip(axes[0, :4] if False else [], []):
        pass

    # Marginal rates: m, n, k in the first row.
    for ax, column in zip(axes[0], ["m", "n", "k"]):
        summary = rate_by(df, column)
        ax.plot(
            summary[column],
            summary["cordial_rate"] * 100,
            marker="o",
            linewidth=2,
        )
        ax.set_title(f"Cordiality vs {column}")
        ax.set_xlabel(column)
        ax.set_ylabel("% cordial")
        ax.set_ylim(0, 100)
        ax.grid(alpha=0.2)

    # t in the second row, first panel.
    ax = axes[1, 0]
    summary = rate_by(df, "t")
    ax.plot(
        summary["t"],
        summary["cordial_rate"] * 100,
        marker="o",
        linewidth=2,
    )
    ax.set_title("Cordiality vs t")
    ax.set_xlabel("t")
    ax.set_ylabel("% cordial")
    ax.set_ylim(0, 100)
    ax.grid(alpha=0.2)

    # m-k heatmap.
    for ax, row, col, title in [
        (axes[1, 1], "m", "k", "Cordiality rate: m vs k"),
        (axes[1, 2], "n", "t", "Cordiality rate: n vs t"),
    ]:
        table = df.groupby([row, col])["cordial"].mean().reset_index()
        matrix = table.pivot(index=row, columns=col, values="cordial")
        data = matrix.to_numpy(dtype=float) * 100

        image = ax.imshow(
            data,
            origin="lower",
            aspect="auto",
            interpolation="nearest",
            vmin=0,
            vmax=100,
        )

        ax.set_xticks(np.arange(len(matrix.columns)))
        ax.set_xticklabels(matrix.columns)
        ax.set_yticks(np.arange(len(matrix.index)))
        ax.set_yticklabels(matrix.index)
        ax.set_xlabel(col)
        ax.set_ylabel(row)
        ax.set_title(title)

        for i in range(data.shape[0]):
            for j in range(data.shape[1]):
                if np.isfinite(data[i, j]):
                    ax.text(
                        j,
                        i,
                        f"{data[i, j]:.0f}",
                        ha="center",
                        va="center",
                        fontsize=8,
                    )

    fig.suptitle(
        "Ala(m,G,k) cordiality overview",
        fontsize=16,
    )

    path = OUTPUT_DIR / "ala_cordiality_overview.png"
    fig.tight_layout(rect=(0, 0, 1, 0.96))
    fig.savefig(path, dpi=180, bbox_inches="tight")
    plt.close(fig)
    print(f"Saved: {path}")


def main() -> int:
    OUTPUT_DIR.mkdir(parents=True, exist_ok=True)

    with INPUT_FILE.open("r", encoding="utf-8") as f:
        text = f.read()

    df = parse_results(INPUT_FILE)
    verify_data(df, text)

    # Marginal effects.
    plot_marginal_rates(df)

    # Pairwise heatmaps.
    pivot_heatmap(
        df,
        row="m",
        col="k",
        value="cordial",
        title="Cordiality rate: m versus k",
        filename="05_cordial_rate_m_vs_k.png",
        percent=True,
    )

    pivot_heatmap(
        df,
        row="n",
        col="t",
        value="cordial",
        title="Cordiality rate: n versus t",
        filename="06_cordial_rate_n_vs_t.png",
        percent=True,
    )

    pivot_heatmap(
        df,
        row="m",
        col="k",
        value="cordial",
        title="Number of cordial instances: m versus k",
        filename="07_cordial_count_m_vs_k.png",
        percent=False,
    )

    pivot_heatmap(
        df,
        row="n",
        col="t",
        value="cordial",
        title="Number of cordial instances: n versus t",
        filename="08_cordial_count_n_vs_t.png",
        percent=False,
    )

    # Non-cordiality maps.
    plot_non_cordial_map(
        df,
        row="n",
        col="t",
        filename="09_non_cordial_map_n_vs_t.png",
    )

    plot_non_cordial_map(
        df,
        row="m",
        col="k",
        filename="10_non_cordial_map_m_vs_k.png",
    )

    # Two-dimensional marginal analysis.
    table = (
        df.groupby(["m", "n"])["cordial"]
        .mean()
        .reset_index()
        .pivot(index="m", columns="n", values="cordial")
    )

    fig, ax = plt.subplots(figsize=(8, 6))
    data = table.to_numpy(dtype=float) * 100
    image = ax.imshow(
        data,
        origin="lower",
        aspect="auto",
        interpolation="nearest",
        vmin=0,
        vmax=100,
    )
    ax.set_xticks(np.arange(len(table.columns)))
    ax.set_xticklabels(table.columns)
    ax.set_yticks(np.arange(len(table.index)))
    ax.set_yticklabels(table.index)
    ax.set_xlabel("n")
    ax.set_ylabel("m")
    ax.set_title("Cordiality rate: m versus n")
    for i in range(data.shape[0]):
        for j in range(data.shape[1]):
            if np.isfinite(data[i, j]):
                ax.text(j, i, f"{data[i, j]:.1f}%", ha="center", va="center")
    cb = fig.colorbar(image, ax=ax)
    cb.set_label("Cordiality rate (%)")
    save_show(fig, "11_non_cordial_rate_by_m_n.png")

    plot_parameter_scatter(df)

    plot_overview(df)

    print("\nDone.")
    print(f"Charts are in: {OUTPUT_DIR.resolve()}")

    return 0


if __name__ == "__main__":
    sys.exit(main())
