"""
Full end-to-end test of ARCHON.
Ingests a demo repository and runs an analysis query.

Usage:
    python scripts/test_archon.py
    python scripts/test_archon.py --repo redis-demo --query "Replace Redis with DynamoDB"
"""
import sys
import os
import argparse
import json

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))

import logging
logging.basicConfig(level=logging.WARNING, format="%(levelname)s  %(message)s")


DEMO_REPO_URL = "https://github.com/redis/redis-py.git"
DEMO_QUERY = "What components depend on Redis, and what would be affected if Redis were replaced with an in-memory alternative?"


def main():
    parser = argparse.ArgumentParser(description="Run a full ARCHON analysis")
    parser.add_argument("--repo", default=None, help="Repository name (must be ingested already, or use --url)")
    parser.add_argument("--url", default=None, help="Clone and ingest this URL first")
    parser.add_argument("--local", default=None, help="Use this local path")
    parser.add_argument("--query", default=DEMO_QUERY, help="Change request query")
    parser.add_argument("--ingest", action="store_true", help="Run ingestion before analysis")
    args = parser.parse_args()

    from app.config import settings

    # ── Step 1: Ingest if requested ──────────────────────────────────────────
    if args.ingest or args.url:
        from app.ingestion.repository_loader import clone_repository, get_local_repo
        from app.ingestion.indexer import ingest_repository
        from pathlib import Path

        if args.url:
            url = args.url
            name = args.repo or url.rstrip("/").split("/")[-1].replace(".git", "")
            print(f"\n  Cloning {url}...")
            repo_path = clone_repository(url, name)
        elif args.local:
            repo_path = get_local_repo(args.local)
            name = args.repo or repo_path.name
        else:
            print("  ✗  Provide --url or --local to ingest.")
            sys.exit(1)

        print(f"  Ingesting {name}...")
        summary = ingest_repository(repo_path, name)
        print(f"  ✓  Ingested: {summary['files']} files, {summary['vectors']} vectors")
        repo_name = name

    elif args.local:
        from pathlib import Path
        from app.ingestion.repository_loader import get_local_repo
        from app.ingestion.indexer import ingest_repository

        repo_path = get_local_repo(args.local)
        repo_name = args.repo or repo_path.name
        print(f"  Ingesting local repo {repo_name}...")
        summary = ingest_repository(repo_path, repo_name)
        print(f"  ✓  Ingested: {summary['files']} files, {summary['vectors']} vectors")

    elif args.repo:
        repo_name = args.repo
    else:
        # Default: use any already-ingested repo
        repos_dir = settings.repos_dir
        if repos_dir.exists():
            repos = [d.name for d in repos_dir.iterdir() if d.is_dir()]
        else:
            repos = []

        if repos:
            repo_name = repos[0]
            print(f"  Using existing repository: {repo_name}")
        else:
            print("  No repositories ingested yet.")
            print("  Run: python scripts/test_archon.py --url https://github.com/redis/redis-py.git --ingest")
            sys.exit(0)

    # ── Step 2: Run analysis ─────────────────────────────────────────────────
    from app.orchestrator.orchestrator import run_analysis

    print(f"\n{'='*60}")
    print(f"  ARCHON Analysis")
    print(f"{'='*60}")
    print(f"  Repository : {repo_name}")
    print(f"  Query      : {args.query}")
    print(f"{'='*60}\n")

    decision = run_analysis(
        repository_name=repo_name,
        user_query=args.query,
    )

    # ── Step 3: Display results ──────────────────────────────────────────────
    print(f"\n{'='*60}")
    print("  RECOMMENDATION")
    print(f"{'='*60}")
    print(f"  {decision.recommendation}\n")

    print("  REASONING")
    print(f"  {decision.reasoning[:400] if decision.reasoning else 'N/A'}\n")

    if decision.direct_impact:
        print("  DIRECT IMPACT")
        for c in decision.direct_impact:
            print(f"    • {c}")
        print()

    if decision.indirect_impact:
        print("  INDIRECT IMPACT")
        for c in decision.indirect_impact:
            print(f"    • {c}")
        print()

    if decision.security_implications:
        print("  SECURITY IMPLICATIONS")
        for s in decision.security_implications[:3]:
            print(f"    • {s}")
        print()

    if decision.risks:
        print("  RISKS")
        for r in decision.risks[:3]:
            if isinstance(r, dict):
                print(f"    [{r.get('level','?')}] {r.get('description','')}")
            else:
                print(f"    • {r}")
        print()

    if decision.alternatives:
        print("  ALTERNATIVES")
        for alt in decision.alternatives[:3]:
            print(f"    • {alt}")
        print()

    if decision.historical_context:
        print("  HISTORICAL CONTEXT")
        print(f"  {decision.historical_context[:300]}\n")

    if decision.evidence:
        print("  EVIDENCE")
        for ev in decision.evidence[:4]:
            if isinstance(ev, dict):
                print(f"    [{ev.get('type','?')}] {ev.get('source','?')}: {str(ev.get('content',''))[:80]}")
            else:
                print(f"    • {ev}")
        print()

    if decision.uncertainties:
        print("  UNCERTAINTIES")
        for u in decision.uncertainties[:3]:
            print(f"    • {u}")
        print()

    print(f"{'='*60}")
    print(f"  Confidence          : {decision.confidence:.2f}")
    print(f"  Processing time     : {decision.processing_time_seconds}s")
    print(f"  Session ID          : {decision.session_id}")
    if decision.agent_findings.get("repository"):
        mode = decision.agent_findings["repository"].get("mode", "live")
        if mode == "placeholder":
            print(f"\n  ⚠  Running in PLACEHOLDER mode — add GROQ_API_KEY to .env for real analysis")
    print(f"{'='*60}\n")


if __name__ == "__main__":
    main()
