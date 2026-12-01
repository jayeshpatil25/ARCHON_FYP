"""
Tests for the Change Impact Agent.
"""
import pytest


def test_impact_agent_runs(mock_state, sample_repo_findings):
    mock_state["repository_findings"] = sample_repo_findings
    from app.agents.impact_agent import impact_agent

    result_state = impact_agent(mock_state)

    assert "impact_findings" in result_state
    findings = result_state["impact_findings"]
    assert isinstance(findings, dict)
    assert "change_requested" in findings


def test_impact_agent_sets_change_requested(mock_state):
    from app.agents.impact_agent import impact_agent

    result_state = impact_agent(mock_state)
    assert result_state["impact_findings"]["change_requested"] == mock_state["user_query"]


def test_extract_target_component():
    from app.agents.impact_agent import _extract_target_component

    component = _extract_target_component("Replace Redis with DynamoDB", {})
    assert component.lower() == "redis"

    component2 = _extract_target_component("Migrate from PostgreSQL to MySQL", {})
    assert "postgresql" in component2.lower() or "postgres" in component2.lower()
