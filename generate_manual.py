# -*- coding: utf-8 -*-
"""
生成班级学生积分管理系统功能使用说明书（Word 文档）
"""

from docx import Document
from docx.shared import Pt, RGBColor, Inches
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.oxml.ns import qn

def create_user_manual():
    # 创建文档
    doc = Document()
    
    # 设置中文字体
    doc.styles['Normal'].font.name = u'微软雅黑'
    doc.styles['Normal']._element.rPr.rFonts.set(qn('w:eastAsia'), u'微软雅黑')
    doc.styles['Normal'].font.size = Pt(10.5)
    
    # ========== 封面 ==========
    # 标题
    title = doc.add_paragraph()
    title.alignment = WD_ALIGN_PARAGRAPH.CENTER
    title_run = title.add_run('班级学生积分管理系统\n功能使用说明书')
    title_run.font.size = Pt(22)
    title_run.font.bold = True
    title_run.font.name = u'微软雅黑'
    title_run._element.rPr.rFonts.set(qn('w:eastAsia'), u'微软雅黑')
    
    # 副标题
    subtitle = doc.add_paragraph()
    subtitle.alignment = WD_ALIGN_PARAGRAPH.CENTER
    subtitle_run = subtitle.add_run('V1.0.0')
    subtitle_run.font.size = Pt(14)
    subtitle_run.font.name = u'微软雅黑'
    subtitle_run._element.rPr.rFonts.set(qn('w:eastAsia'), u'微软雅黑')
    
    # 空行
    for _ in range(8):
        doc.add_paragraph()
    
    # 底部信息
    info = doc.add_paragraph()
    info.alignment = WD_ALIGN_PARAGRAPH.CENTER
    info_run = info.add_run('编制日期：2026 年 3 月\n')
    info_run.font.size = Pt(12)
    info_run.font.name = u'微软雅黑'
    info_run._element.rPr.rFonts.set(qn('w:eastAsia'), u'微软雅黑')
    
    doc.add_page_break()
    
    # ========== 目录 ==========
    toc_title = doc.add_heading('目录', level=1)
    
    doc.add_paragraph('一、软件简介 ................................................. 1')
    doc.add_paragraph('二、安装与启动 ............................................... 2')
    doc.add_paragraph('三、主界面说明 ............................................... 3')
    doc.add_paragraph('四、功能操作详解 ............................................. 4')
    doc.add_paragraph('    4.1 导入学生名单 ........................................... 4')
    doc.add_paragraph('    4.2 加分/减分操作 .......................................... 5')
    doc.add_paragraph('    4.3 查看积分记录 ........................................... 6')
    doc.add_paragraph('    4.4 删除积分记录 ........................................... 7')
    doc.add_paragraph('    4.5 数据备份与恢复 ......................................... 8')
    doc.add_paragraph('五、常见问题解答 ............................................. 9')
    doc.add_paragraph('六、技术支持 ................................................ 10')
    
    doc.add_page_break()
    
    # ========== 第一章：软件简介 ==========
    doc.add_heading('一、软件简介', level=1)
    
    doc.add_paragraph('班级学生积分管理系统是一款专为班级管理的积分管理工具，用于记录和管理学生的积分变动情况。')
    
    doc.add_heading('1.1 主要功能', level=2)
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('学生名单管理：支持批量导入 CSV 格式的学生名单')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('积分加减操作：为选中的学生进行加分或减分操作')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('积分记录追踪：查看每个学生完整的积分变动历史')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('数据备份恢复：导出/导入学生和积分记录，支持数据迁移')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('右键删除记录：删除错误的积分记录，自动重新计算积分')
    
    doc.add_heading('1.2 技术特点', level=2)
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('基于 Qt6 框架开发，界面简洁美观')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('使用 SQLite 数据库，数据安全可靠')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('支持 CSV 格式导入导出，方便数据迁移')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('自动积分计算，删除记录后自动重新计算')
    
    doc.add_page_break()
    
    # ========== 第二章：安装与启动 ==========
    doc.add_heading('二、安装与启动', level=1)
    
    doc.add_heading('2.1 系统要求', level=2)
    table = doc.add_table(rows=1, cols=2)
    table.style = 'Table Grid'
    hdr_cells = table.rows[0].cells
    hdr_cells[0].text = '项目'
    hdr_cells[1].text = '要求'
    
    requirements = [
        ('操作系统', 'Windows 7/10/11'),
        ('内存', '2GB 以上'),
        ('硬盘空间', '100MB 可用空间'),
        ('运行库', 'Microsoft Visual C++ Redistributable'),
    ]
    
    for item, value in requirements:
        row_cells = table.add_row().cells
        row_cells[0].text = item
        row_cells[1].text = value
    
    doc.add_heading('2.2 启动程序', level=2)
    doc.add_paragraph('双击 ClassManager.exe 即可启动程序。程序首次运行时会自动创建数据库文件 class_points.db。')
    
    doc.add_heading('2.3 数据库文件位置', level=2)
    doc.add_paragraph('数据库文件 class_points.db 保存在程序运行目录下。如需备份数据，请复制该文件。')
    
    doc.add_page_break()
    
    # ========== 第三章：主界面说明 ==========
    doc.add_heading('三、主界面说明', level=1)
    
    doc.add_paragraph('程序主界面分为以下几个区域：')
    
    doc.add_heading('3.1 工具栏区域', level=2)
    table = doc.add_table(rows=1, cols=2)
    table.style = 'Table Grid'
    hdr_cells = table.rows[0].cells
    hdr_cells[0].text = '按钮'
    hdr_cells[1].text = '功能说明'
    
    buttons = [
        ('📥 导入学生', '从 CSV 文件导入学生名单'),
        ('📤 导出学生', '导出当前学生名单和积分到 CSV'),
        ('➕ 加分', '为选中的学生加分'),
        ('➖ 减分', '对选中的学生减分'),
        ('💾 备份记录', '导出所有积分变动记录'),
        ('📂 恢复记录', '从 CSV 文件导入积分记录'),
    ]
    
    for btn, desc in buttons:
        row_cells = table.add_row().cells
        row_cells[0].text = btn
        row_cells[1].text = desc
    
    doc.add_heading('3.2 学生列表区域', level=2)
    doc.add_paragraph('显示所有学生的信息，包括学号、姓名和当前积分。点击选中一个学生后，下方会显示该学生的积分记录。')
    
    doc.add_heading('3.3 积分记录区域', level=2)
    doc.add_paragraph('显示选中学生的积分变动历史，包括姓名、日期、变动分数、原因和变动后积分。右键点击可以删除选中的记录。')
    
    doc.add_page_break()
    
    # ========== 第四章：功能操作详解 ==========
    doc.add_heading('四、功能操作详解', level=1)
    
    doc.add_heading('4.1 导入学生名单', level=2)
    
    doc.add_paragraph('操作步骤：')
    p = doc.add_paragraph(style='List Number')
    p.add_run('点击工具栏的 "📥 导入学生" 按钮')
    p = doc.add_paragraph(style='List Number')
    p.add_run('在弹出的文件选择对话框中选择 CSV 文件')
    p = doc.add_paragraph(style='List Number')
    p.add_run('点击"打开"按钮，系统会自动导入学生名单')
    
    doc.add_paragraph('CSV 文件格式：', style='Intense Quote')
    
    table = doc.add_table(rows=1, cols=3)
    table.style = 'Table Grid'
    hdr_cells = table.rows[0].cells
    hdr_cells[0].text = '学号'
    hdr_cells[1].text = '姓名'
    hdr_cells[2].text = '积分（可选）'
    
    data = [
        ('20240101', '张三', '85'),
        ('20240102', '李四', '92'),
        ('20240103', '王五', ''),
    ]
    
    for row_data in data:
        row_cells = table.add_row().cells
        for i, cell_data in enumerate(row_data):
            row_cells[i].text = cell_data
    
    doc.add_paragraph('注意事项：', style='Intense Quote')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('CSV 文件第一行应为表头（学号，姓名，积分）')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('积分列可选，如果为空则默认为 0')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('文件编码支持 UTF-8 或 GBK')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('导入时会清空现有学生数据，只保留新导入的数据')
    
    doc.add_page_break()
    
    doc.add_heading('4.2 加分/减分操作', level=2)
    
    doc.add_paragraph('操作步骤：')
    p = doc.add_paragraph(style='List Number')
    p.add_run('在学生列表中选中一个学生')
    p = doc.add_paragraph(style='List Number')
    p.add_run('点击 "➕ 加分" 或 "➖ 减分" 按钮')
    p = doc.add_paragraph(style='List Number')
    p.add_run('在弹出的对话框中填写：')
    
    sub_table = doc.add_table(rows=1, cols=2)
    sub_table.style = 'Table Grid'
    sub_hdr = sub_table.rows[0].cells
    sub_hdr[0].text = '字段'
    sub_hdr[1].text = '说明'
    
    fields = [
        ('日期', '默认为当天，可手动修改'),
        ('分数', '整数，默认为 1'),
        ('原因', '必填，说明加分/减分的原因'),
    ]
    
    for field, desc in fields:
        row = sub_table.add_row().cells
        row[0].text = field
        row[1].text = desc
    
    p = doc.add_paragraph(style='List Number')
    p.add_run('点击"确定"按钮完成操作')
    
    doc.add_paragraph('操作完成后：', style='Intense Quote')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('学生的当前积分会自动更新')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('积分记录中会新增一条记录')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('系统会弹出提示框显示操作结果')
    
    doc.add_page_break()
    
    doc.add_heading('4.3 查看积分记录', level=2)
    
    doc.add_heading('查看单个学生的记录', level=3)
    doc.add_paragraph('在学生列表中点击选中一个学生，下方积分记录区域会自动显示该学生的所有积分变动记录。')
    
    doc.add_heading('查看所有学生的记录', level=3)
    doc.add_paragraph('点击 "📋 查看全部记录" 按钮，可以查看所有学生的积分变动记录汇总。')
    
    doc.add_paragraph('积分记录表格列说明：', style='Intense Quote')
    
    table = doc.add_table(rows=1, cols=2)
    table.style = 'Table Grid'
    hdr_cells = table.rows[0].cells
    hdr_cells[0].text = '列名'
    hdr_cells[1].text = '说明'
    
    cols_desc = [
        ('姓名', '学生姓名'),
        ('日期', '变动日期，格式为 YYYY-MM-DD'),
        ('变动分数', '加分显示为 +5，减分显示为 -3'),
        ('原因', '积分变动的原因说明'),
        ('变动后积分', '变动后的积分余额'),
    ]
    
    for col, desc in cols_desc:
        row_cells = table.add_row().cells
        row_cells[0].text = col
        row_cells[1].text = desc
    
    doc.add_page_break()
    
    doc.add_heading('4.4 删除积分记录', level=2)
    
    doc.add_paragraph('当积分记录有误时，可以通过右键菜单删除记录。')
    
    doc.add_paragraph('操作步骤：')
    p = doc.add_paragraph(style='List Number')
    p.add_run('在积分记录表格中选中一条记录')
    p = doc.add_paragraph(style='List Number')
    p.add_run('右键点击表格，弹出菜单')
    p = doc.add_paragraph(style='List Number')
    p.add_run('选择 "🗑️ 删除选中记录"')
    p = doc.add_paragraph(style='List Number')
    p.add_run('在确认对话框中点击"是"')
    
    doc.add_paragraph('删除后的处理：', style='Intense Quote')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('该条积分记录会被删除')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('系统会重新计算该学生的所有积分记录')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('学生的当前积分会自动更新')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('所有记录的余额字段会重新计算')
    
    doc.add_page_break()
    
    doc.add_heading('4.5 数据备份与恢复', level=2)
    
    doc.add_heading('备份学生数据', level=3)
    doc.add_paragraph('操作步骤：')
    p = doc.add_paragraph(style='List Number')
    p.add_run('点击 "📤 导出学生" 按钮')
    p = doc.add_paragraph(style='List Number')
    p.add_run('选择保存位置和文件名')
    p = doc.add_paragraph(style='List Number')
    p.add_run('点击"保存"按钮')
    
    doc.add_heading('备份积分记录', level=3)
    doc.add_paragraph('操作步骤：')
    p = doc.add_paragraph(style='List Number')
    p.add_run('点击 "💾 备份记录" 按钮')
    p = doc.add_paragraph(style='List Number')
    p.add_run('选择保存位置和文件名')
    p = doc.add_paragraph(style='List Number')
    p.add_run('点击"保存"按钮')
    
    doc.add_heading('恢复学生数据', level=3)
    doc.add_paragraph('操作步骤：')
    p = doc.add_paragraph(style='List Number')
    p.add_run('点击 "📥 导入学生" 按钮')
    p = doc.add_paragraph(style='List Number')
    p.add_run('选择之前导出的 CSV 文件')
    p = doc.add_paragraph(style='List Number')
    p.add_run('点击"打开"按钮')
    
    doc.add_heading('恢复积分记录', level=3)
    doc.add_paragraph('操作步骤：')
    p = doc.add_paragraph(style='List Number')
    p.add_run('点击 "📂 恢复记录" 按钮')
    p = doc.add_paragraph(style='List Number')
    p.add_run('选择积分记录备份文件')
    p = doc.add_paragraph(style='List Number')
    p.add_run('在确认对话框中点击"是"（会清空当前记录）')
    
    doc.add_paragraph('⚠️ 重要提示：', style='Intense Quote')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('恢复积分记录会清空当前所有记录，请先备份现有数据！')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('建议定期备份学生和积分记录数据')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('备份文件请妥善保存，避免丢失')
    
    doc.add_page_break()
    
    # ========== 第五章：常见问题解答 ==========
    doc.add_heading('五、常见问题解答', level=1)
    
    faq = [
        ('导入 CSV 文件失败怎么办？', '1. 检查 CSV 格式是否正确（至少包含学号、姓名两列）\n2. 确保文件编码为 UTF-8 或 GBK\n3. 检查是否有空行或格式错误的行\n4. 确保 CSV 文件没有被其他程序占用'),
        ('删除记录后积分计算不正确？', '系统会自动重新计算积分。如果仍有问题，可以尝试：\n1. 查看积分记录是否有异常数据\n2. 恢复备份的数据\n3. 手动重新录入正确的记录'),
        ('如何完全重置所有数据？', '1. 关闭程序\n2. 删除程序目录下的 class_points.db 文件\n3. 重新运行程序'),
        ('换电脑后如何迁移数据？', '方法一（推荐）：\n1. 在原电脑上导出学生和积分记录\n2. 在新电脑上安装程序\n3. 导入学生和积分记录\n\n方法二：\n直接复制 class_points.db 文件到新电脑的程序目录下'),
        ('积分记录可以修改吗？', '当前版本不支持直接修改记录。如果记录有误，可以：\n1. 删除错误的记录\n2. 重新添加正确的记录'),
        ('最多可以管理多少学生？', 'SQLite 数据库支持百万级数据量，完全可以满足班级管理需求。'),
    ]
    
    for question, answer in faq:
        doc.add_heading(question, level=2)
        doc.add_paragraph(answer)
    
    doc.add_page_break()
    
    # ========== 第六章：技术支持 ==========
    doc.add_heading('六、技术支持', level=1)
    
    doc.add_paragraph('如遇到软件使用问题，请尝试以下解决方法：')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('查看本使用说明书')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('查看常见问题解答章节')
    p = doc.add_paragraph(style='List Bullet')
    p.add_run('联系系统管理员')
    
    doc.add_paragraph('\n版本信息：', style='Intense Quote')
    doc.add_paragraph('软件版本：V1.0.0\n发布日期：2026 年 3 月\n开发框架：Qt 6.x\n数据库：SQLite 3')
    
    # 保存文档
    doc.save('班级学生积分管理系统_功能使用说明书.docx')
    print('文档生成成功：班级学生积分管理系统_功能使用说明书.docx')

if __name__ == '__main__':
    create_user_manual()
