# Technical Report & Paper: Unspaced Continuous Chinese-English Mixed IME Decoding

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25835510.svg)](https://doi.org/10.5281/zenodo.25835510)

> **Author**: [@hawx123123](https://github.com/hawx123123)  
> **Contact**: `165317423@qq.com`  
> **Permanent Zenodo DOI**: [`10.5281/zenodo.25835510`](https://doi.org/10.5281/zenodo.25835510) ([Record](https://zenodo.org/records/25835510))  
> **Reference Implementation**: [`nova-windows-cad-game`](https://github.com/hawx123123/nova-windows-cad-game) (`commit e0f217d`)  
> **Date**: 2026-12-31 (Preprint V1.0)

## Documents

- **Full Academic Paper (CN/EN Abstracts, MLF Theory, Theorem 1 Proof, 5 Tables & 4 Figures)**: [`paper_cn.md`](paper_cn.md)
- **Readable Technical Whitepaper (Engineering Deep-Dive)**: [`whitepaper_cn.md`](whitepaper_cn.md)

## Key Figures

| Architecture & Three-Layer Cooperative Pipeline | 5-Way Strictly Monotonic Ablation (Track D, N=296) |
|---|---|
| ![Architecture](figures/fig1_architecture.png) | ![Ablation](figures/fig2_ablation.png) |

| OmniBench-6000 (N=896) & 3×5,000 Closed-Loop Generalization | Real CPU Keystroke Latency & Orthogonal Model Comparison |
|---|---|
| ![OmniBench](figures/fig3_omnibench_closedloop.png) | ![Latency](figures/fig4_latency_tradeoff.png) |

## Core Results (Stock 110.8 MB `Nova-1` Pure-Chinese GPT-2, Zero Retraining, 0 MB GPU)

- **3 × 5,000 Disjoint Real Mixed Corpus**: Exact Acc `34.94%–35.24%` → **`54.22%` (+19.13%)**, EN Token F1 `51.50%` → **`67.28%` (+15.78%)**
- **OmniBench-6000 All 4 Tracks (N=896)**:
  - Track A Pure-CN (200): `81.0% → 81.0%` (**0 degradation**, EN FP `2 → 0`)
  - Track B Hard-CN (200): `60.5% → 60.5%` (**0 degradation**)
  - Track C Compose+Typo (200): `58.0% → 66.5%` (**+8.5%**)
  - **Track D Mixed (296)**: `36.49% → 65.20%` (**+28.72%**; Hard Unspaced D-02 **`76.9%`**, Collision D-06 `2.9% → 50.0%` **`+47.1%`**, EN F1 `57.9% → 78.7%`)
- **500-Sentence Pure-CN Control**: **`0.00%` English false positive rate** (`0/500`)
- **Real CPU Keystroke Latency (Alder Lake)**: Pure-CN **`+3.4 ms/key`** (P50 `34.4 ms/key`), Mixed P50 `54.5 ms/key`.
