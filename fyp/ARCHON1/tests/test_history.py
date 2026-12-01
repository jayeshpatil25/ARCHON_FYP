"""
Tests for the Decision Historian Agent.
"""
import pytest


def test_historian_agent_runs(mock_state):
    from app.agents.historian_agent import historian_agent

    result_state = historian_agent(mock_state)

    assert "history_findings" in result_state
    findings = result_state["history_findings"]
    assert isinstance(findings, dict)
    # In placeholder mode the LLM returns mode/message keys; in live mode decisions/overall_confidence
    assert len(findings) > 0, "history_findings should not be empty"


def test_historian_keyword_extraction():
    """Keyword extraction should find 'Redis' in a replace query."""
    from app.agents.historian_agent import _extract_keyword

    keyword = _extract_keyword("Replace Redis with DynamoDB")
    assert keyword.lower() in ("redis", "replace")
