"""
Tests for the Repository Intelligence Agent.
"""
import pytest
from unittest.mock import patch


def test_repository_agent_runs(mock_state):
    """Repository agent should run and populate repository_findings."""
    from app.agents.repository_agent import repository_agent

    result_state = repository_agent(mock_state)

    assert "repository_findings" in result_state
    findings = result_state["repository_findings"]
    assert isinstance(findings, dict)
    # Should have at least the fallback structure
    assert "confidence" in findings


def test_repository_agent_no_crash_on_empty_repo(mock_state):
    """Agent should not crash when there's no data for the repo."""
    mock_state["repository_name"] = "nonexistent-repo-xyz"
    from app.agents.repository_agent import repository_agent

    result_state = repository_agent(mock_state)
    assert "repository_findings" in result_state
    # Errors may be set but we should not raise
    assert isinstance(result_state.get("errors", []), list)


def test_repository_agent_preserves_errors(mock_state):
    """Errors from a previous step should be preserved."""
    mock_state["errors"] = ["previous error"]
    from app.agents.repository_agent import repository_agent

    result_state = repository_agent(mock_state)
    assert "previous error" in result_state["errors"]
