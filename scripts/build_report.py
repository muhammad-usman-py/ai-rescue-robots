#!/usr/bin/env python3
"""Render docs/REPORT.md to report.pdf; optional dependency: reportlab."""
from pathlib import Path
from html import escape
import re
from reportlab.lib import colors
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.enums import TA_LEFT
from reportlab.lib.pagesizes import A4
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle, KeepTogether

root = Path(__file__).resolve().parents[1]
styles = getSampleStyleSheet()
styles.add(ParagraphStyle(name='BodyCustom',fontName='Helvetica',fontSize=10,leading=14,spaceAfter=8))
styles.add(ParagraphStyle(name='CellCustom',fontName='Helvetica',fontSize=8.4,leading=11,spaceAfter=0))
styles['Title'].fontName='Helvetica-Bold'; styles['Title'].fontSize=24
styles['Title'].textColor=colors.HexColor('#12384d')
styles['Heading2'].fontSize=12; styles['Heading2'].leading=15
styles['Heading2'].textColor=colors.HexColor('#12384d'); styles['Heading2'].spaceBefore=13
styles['Heading2'].keepWithNext=True

def inline(text):
    text=escape(text)
    text=re.sub(r'\*\*(.*?)\*\*',r'<b>\1</b>',text)
    return text

lines=(root/'docs/REPORT.md').read_text().splitlines()
story=[]; i=0
while i<len(lines):
    line=lines[i].strip()
    if not line: i+=1; continue
    if line.startswith('# '): story.append(Paragraph(inline(line[2:]),styles['Title'])); i+=1
    elif line.startswith('## '): story.append(Paragraph(inline(line[3:]),styles['Heading2'])); i+=1
    elif line.startswith('|'):
        rows=[]
        while i<len(lines) and lines[i].strip().startswith('|'):
            cells=[x.strip() for x in lines[i].strip().strip('|').split('|')]
            if not all(re.fullmatch(r':?-+:?',c) for c in cells):
                rows.append([Paragraph(inline(c),styles['CellCustom']) for c in cells])
            i+=1
        width=A4[0]-92
        widths=[width*.32,width*.44,width*.24] if len(rows[0])==3 else [width*.32]+[width*.68/6]*6
        table=Table(rows,colWidths=widths,repeatRows=1,hAlign='LEFT')
        table.setStyle(TableStyle([
            ('BACKGROUND',(0,0),(-1,0),colors.HexColor('#dfebf0')),
            ('ROWBACKGROUNDS',(0,1),(-1,-1),[colors.white,colors.HexColor('#f5f7f8')]),
            ('VALIGN',(0,0),(-1,-1),'TOP'),('LEFTPADDING',(0,0),(-1,-1),6),
            ('RIGHTPADDING',(0,0),(-1,-1),6),('TOPPADDING',(0,0),(-1,-1),6),
            ('BOTTOMPADDING',(0,0),(-1,-1),6),('LINEBELOW',(0,0),(-1,0),.6,colors.HexColor('#9bb4c0'))]))
        story.extend([table,Spacer(1,8)])
    else:
        para=[]
        while i<len(lines) and lines[i].strip() and not lines[i].startswith(('#','|')):
            para.append(lines[i].strip()); i+=1
        story.append(Paragraph(inline(' '.join(para)),styles['BodyCustom']))

def footer(canvas,doc):
    canvas.saveState(); canvas.setFont('Helvetica',8); canvas.setFillColor(colors.HexColor('#526875'))
    canvas.drawString(46,25,'AI Rescue Robots | Phase 2 | 17 November 2026')
    canvas.drawRightString(A4[0]-46,25,f'Page {doc.page}'); canvas.restoreState()

SimpleDocTemplate(str(root/'report.pdf'),pagesize=A4,rightMargin=46,leftMargin=46,
                  topMargin=38,bottomMargin=42,title='AI Rescue Robots - Phase 2 Technical Report',
                  author='Muhammad Usman, Hammad Muddassir, Muhammad Hussnain').build(story,onFirstPage=footer,onLaterPages=footer)
print(root/'report.pdf')
